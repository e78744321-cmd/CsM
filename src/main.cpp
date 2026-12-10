#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;

namespace {
    void playClickSound(bool down) {
        auto* mod = Mod::get();
        if (!mod->getSettingValue<bool>("enabled")) {
            return;
        }

        if (down || mod->getSettingValue<bool>("sound-on-release")) {
            FMODAudioEngine::sharedEngine()->playEffect("mouse-click.wav"_spr);
        }
    }

    void syncHoldState(bool down, bool& held) {
        if (down == held) {
            return;
        }
        held = down;
        playClickSound(down);
    }

    bool isJumpHeld(PlayerObject* player) {
        if (!player) {
            return false;
        }
        auto it = player->m_holdingButtons.find(static_cast<int>(PlayerButton::Jump));
        return it != player->m_holdingButtons.end() && it->second;
    }
}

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

        bool& held = isPlayer1 ? m_fields->p1Held : m_fields->p2Held;
        syncHoldState(down, held);
    }

    void processCommands(float dt, bool isHalfTick, bool isLastTick) {
        GJBaseGameLayer::processCommands(dt, isHalfTick, isLastTick);

        if (!PlayLayer::get()) {
            return;
        }

        if (m_player1) {
            syncHoldState(isJumpHeld(m_player1), m_fields->p1Held);
        }

        if (m_gameState.m_isDualMode && m_player2) {
            syncHoldState(isJumpHeld(m_player2), m_fields->p2Held);
        } else {
            m_fields->p2Held = false;
        }
    }

    void resetLevelVariables() {
        GJBaseGameLayer::resetLevelVariables();
        m_fields->p1Held = false;
        m_fields->p2Held = false;
    }
};

class $modify(MAXMouseClickSoundPlayer, PlayerObject) {
    bool pushButton(PlayerButton button) {
        bool result = PlayerObject::pushButton(button);

        if (button != PlayerButton::Jump) {
            return result;
        }

        auto* pl = PlayLayer::get();
        if (!pl) {
            return result;
        }

        auto* layer = static_cast<MAXMouseClickSoundLayer*>(static_cast<GJBaseGameLayer*>(pl));
        if (this == pl->m_player1) {
            syncHoldState(true, layer->m_fields->p1Held);
        } else if (pl->m_gameState.m_isDualMode && this == pl->m_player2) {
            syncHoldState(true, layer->m_fields->p2Held);
        }

        return result;
    }

    bool releaseButton(PlayerButton button) {
        bool result = PlayerObject::releaseButton(button);

        if (button != PlayerButton::Jump) {
            return result;
        }

        auto* pl = PlayLayer::get();
        if (!pl) {
            return result;
        }

        auto* layer = static_cast<MAXMouseClickSoundLayer*>(static_cast<GJBaseGameLayer*>(pl));
        if (this == pl->m_player1) {
            syncHoldState(false, layer->m_fields->p1Held);
        } else if (pl->m_gameState.m_isDualMode && this == pl->m_player2) {
            syncHoldState(false, layer->m_fields->p2Held);
        }

        return result;
    }
};
