#pragma once

#include <NeoNative/HostAPI.h>

namespace neo {

class Mod {
public:
    virtual ~Mod() = default;

    virtual const char* getID() const noexcept = 0;

    virtual const char* getVersion() const noexcept = 0;

    virtual bool onLoad(
        const NeoNativeHostV1& host
    ) {
        return true;
    }

    virtual void onGameReady() {}

    virtual void onUnload() {}
};

}
