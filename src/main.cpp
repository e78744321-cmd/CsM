#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>

using namespace geode::prelude;

class $modify(MAXMouseClickSoundLayer, GJBaseGameLayer) {
    struct Fields {
        bool p1Held = false;
        bool p2Held = false;
    };

    void handleButton(bool down, int button, bool isPlayer1) {
        GJBaseGameLayer::handleButton(down, button, isPlayer1);

        if (!PlayLayer::get()) {
            return;
        }

        if (button != static_cast<int>(PlayerButton::Jump)) {
            return;
        }

        auto* mod = Mod::get();
        if (!mod->getSettingValue<bool>("enabled")) {
            return;
        }

        bool& held = isPlayer1 ? m_fields->p1Held : m_fields->p2Held;
        if (down == held) {
            return;
        }
        held = down;

        if (down || mod->getSettingValue<bool>("sound-on-release")) {
            FMODAudioEngine::sharedEngine()->playEffect("mouse-click.wav"_spr);
        }
    }
};
