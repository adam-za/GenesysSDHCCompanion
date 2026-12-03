// SPDX-License-Identifier: BSD-3-Clause
// Optional reporting companion. No MMIO, storage operations or system patches.
#include <Headers/plugin_start.hpp>
#include <Headers/kern_api.hpp>
#include <IOKit/pci/IOPCIDevice.h>
#include <libkern/c++/OSData.h>
#include <libkern/c++/OSString.h>

static const char *disableArgs[] = { "-gsdcoff" };
static const char *debugArgs[] = { "-gsdcdbg" };
static const char *betaArgs[] = { "-gsdcbeta" };

static void pluginStart() {
    DBGLOG("GSDC", "GenesysSDHCCompanion enabled; public metadata only");
}

PluginConfiguration ADDPR(config) = {
    xStringify(PRODUCT_NAME), parseModuleVersion(xStringify(MODULE_VERSION)),
    LiluAPI::AllowNormal,
    disableArgs, arrsize(disableArgs), debugArgs, arrsize(debugArgs), betaArgs, arrsize(betaArgs),
    KernelVersion::Monterey, KernelVersion::Sequoia, pluginStart
};

static const char *modelForDevice(UInt16 id) {
    switch (id) {
        case 0x9750: return "Genesys Logic GL9750 SD Card Reader";
        case 0x9755: return "Genesys Logic GL9755 SD Card Reader";
        case 0x9767: return "Genesys Logic GL9767 SD Card Reader";
        default: return nullptr;
    }
}

// Match exclusively on our own controller class in a separate IOKit category.
class GenesysCompanionReporter final : public IOService {
    OSDeclareDefaultStructors(GenesysCompanionReporter);
    IOPCIDevice *_pci = nullptr;
    OSObject *_previousModel = nullptr;
    OSData *_publishedModel = nullptr;
public:
    bool start(IOService *provider) override {
        if (!ADDPR(startSuccess) || !provider) return false;
        auto *bundleObject = provider->copyProperty("CFBundleIdentifier");
        auto *bundle = OSDynamicCast(OSString, bundleObject);
        const bool correctBundle = bundle && bundle->isEqualTo("com.adamza.GenesysSDHC");
        if (bundleObject) bundleObject->release();
        if (!correctBundle) return false;
        auto *pci = OSDynamicCast(IOPCIDevice, provider->getProvider());
        if (!pci || pci->configRead16(kIOPCIConfigVendorID) != 0x17a0) return false;
        const UInt16 device = pci->configRead16(kIOPCIConfigDeviceID);
        const char *model = modelForDevice(device);
        if (!model || !IOService::start(provider)) return false;

        setProperty("model", model);
        setProperty("vendor", "Genesys Logic");
        setProperty("GenesysSDHCCompanionModel", model);
        setProperty("GenesysSDHCCompanionVendorID", 0x17a0, 16);
        setProperty("GenesysSDHCCompanionDeviceID", device, 16);
        setProperty("GenesysSDHCCompanionStatus", "MetadataPublished");

        // Standard PCI reporting consumers commonly expect the model as a
        // NUL-terminated OSData value. Preserve an existing unrelated override.
        auto *prior = pci->copyProperty("model");
        auto *priorString = OSDynamicCast(OSString, prior);
        if (!prior || (priorString && priorString->isEqualTo(model))) {
            auto *data = OSData::withBytes(model, static_cast<unsigned>(strlen(model) + 1));
            if (data) {
                if (pci->setProperty("model", data)) {
                    _pci = pci; _pci->retain();
                    _previousModel = prior;
                    prior = nullptr;
                    _publishedModel = data;
                    setProperty("GenesysSDHCCompanionPCIMetadata", "ModelDataPublished");
                } else {
                    data->release();
                }
            }
        }
        if (prior) prior->release();
        registerService();
        return true;
    }
    void stop(IOService *provider) override {
        auto *currentModel = _pci ? _pci->copyProperty("model") : nullptr;
        if (_pci && _publishedModel && currentModel == _publishedModel) {
            if (_previousModel) _pci->setProperty("model", _previousModel);
            else _pci->removeProperty("model");
        }
        if (currentModel) currentModel->release();
        if (_previousModel) { _previousModel->release(); _previousModel = nullptr; }
        if (_publishedModel) { _publishedModel->release(); _publishedModel = nullptr; }
        if (_pci) { _pci->release(); _pci = nullptr; }
        IOService::stop(provider);
    }
};
OSDefineMetaClassAndStructors(GenesysCompanionReporter, IOService);
