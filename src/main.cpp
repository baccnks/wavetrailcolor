#include <Geode/Geode.hpp>
#include <Geode/ui/GeodeUI.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;

// Cambia el color del trail del wave
class $modify(WaveColorPlayer, PlayerObject) {
    void update(float dt) {
        PlayerObject::update(dt);

        auto mod = Mod::get();
        if (!mod->getSettingValue<bool>("enabled")) return;
        if (!m_waveTrail) return;

        // Solo dentro de un nivel o del editor (no en los iconos del menú)
        auto gl = typeinfo_cast<GJBaseGameLayer*>(GameManager::get()->m_gameLayer);
        if (!gl) return;

        bool isP2 = (gl->m_player2 == this);

        ccColor3B color = mod->getSettingValue<ccColor3B>("p1-color");
        if (isP2 && mod->getSettingValue<bool>("separate-p2")) {
            color = mod->getSettingValue<ccColor3B>("p2-color");
        }

        m_waveTrail->setColor(color);
    }
};

// Botón en el menú de pausa para abrir los ajustes del mod
class $modify(WavePauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto spr = CircleButtonSprite::createWithSpriteFrameName(
            "GJ_optionsBtn02_001.png", 0.9f,
            CircleBaseColor::Green, CircleBaseSize::Medium
        );
        auto btn = CCMenuItemSpriteExtra::create(
            spr, this, menu_selector(WavePauseLayer::onWaveSettings)
        );
        btn->setID("wave-trail-settings-button"_spr);

        auto menu = CCMenu::create();
        menu->setID("wave-trail-settings-menu"_spr);
        menu->setPosition({0.f, 0.f});
        btn->setPosition({34.f, 40.f});
        menu->addChild(btn);
        this->addChild(menu);
    }

    void onWaveSettings(CCObject*) {
        openSettingsPopup(Mod::get());
    }
};
