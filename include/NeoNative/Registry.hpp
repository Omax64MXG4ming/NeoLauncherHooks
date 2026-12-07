#pragma once

#include <NeoNative/Mod.hpp>
#include <vector>

namespace neo {

class Registry {
public:
    static Registry& get();

    bool registerMod(Mod* mod);

    bool initialize(
        const NeoNativeHostV1* host
    );

    void notifyGameReady();

    void shutdown();

    const NeoNativeHostV1* getHost() const;

private:
    const NeoNativeHostV1* m_host = nullptr;

    std::vector<Mod*> m_mods;

    bool m_initialized = false;
    bool m_gameReady = false;
};

}
