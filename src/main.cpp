#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;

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
