#include <NeoNative/Mod.hpp>

namespace neo::mods {

class LoadingMessages final : public neo::Mod {
public:

    const char* getID() const noexcept override {
        return "neo.loading-messages";
    }

    const char* getVersion() const noexcept override {
        return "1.0.0";
    }

    bool onLoad(
        const NeoNativeHostV1& host
    ) override {
        if (host.log) {
            host.log(
                host.context,
                1,
                "LoadingMessages initialized"
            );
        }

        return true;
    }

    void onGameReady() override {
        // Aquí se activará la modificación
        // de LoadingLayer en la siguiente etapa.
    }
};

static LoadingMessages instance;

struct Registration {
    Registration() {
        neo::Registry::get().registerMod(&instance);
    }
};

static Registration registration;

}
