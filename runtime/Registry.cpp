#include <NeoNative/Registry.hpp>

#include <cstring>

namespace neo {

Registry& Registry::get() {
    static Registry instance;
    return instance;
}

bool Registry::registerMod(Mod* mod) {
    if (!mod || m_initialized)
        return false;

    for (auto* existing : m_mods) {
        if (std::strcmp(
            existing->getID(),
            mod->getID()
        ) == 0) {
            return false;
        }
    }

    m_mods.push_back(mod);

    return true;
}

bool Registry::initialize(
    const NeoNativeHostV1* host
) {
    if (m_initialized || !host)
        return false;

    if (host->abiVersion != NEO_NATIVE_ABI_VERSION)
        return false;

    if (host->structSize < sizeof(NeoNativeHostV1))
        return false;

    m_host = host;

    m_initialized = true;

    for (auto* mod : m_mods) {
        if (!mod->onLoad(*m_host)) {
            if (m_host->log) {
                m_host->log(
                    m_host->context,
                    2,
                    mod->getID()
                );
            }
        }
    }

    return true;
}

void Registry::notifyGameReady() {
    if (!m_initialized || m_gameReady)
        return;

    m_gameReady = true;

    for (auto* mod : m_mods) {
        mod->onGameReady();
    }
}

void Registry::shutdown() {
    if (!m_initialized)
        return;

    for (auto it = m_mods.rbegin();
         it != m_mods.rend(); ++it) {
        (*it)->onUnload();
    }

    m_gameReady = false;
    m_initialized = false;
    m_host = nullptr;
}

const NeoNativeHostV1* Registry::getHost() const {
    return m_host;
}

}
