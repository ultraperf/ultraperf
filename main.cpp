#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/GameObject.hpp>

using namespace geode::prelude;

static bool opt(char const* k) { return Mod::get()->getSettingValue<bool>(k); }

class $modify(UPPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;
        if (opt("no-background") && m_background) m_background->setVisible(false);
        if (opt("no-ground")) {
            if (m_groundLayer) m_groundLayer->setVisible(false);
            if (m_groundLayer2) m_groundLayer2->setVisible(false);
        }
        if (opt("no-ui")) {
            if (m_progressBar) m_progressBar->setVisible(false);
            if (m_percentageLabel) m_percentageLabel->setVisible(false);
        }
        return true;
    }
};

class $modify(UPBaseLayer, GJBaseGameLayer) {
    CCParticleSystemQuad* createParticle(int a, char const* b, int c, tCCPositionType d) {
        auto p = GJBaseGameLayer::createParticle(a, b, c, d);
        if (p && opt("no-particles")) {
            p->setEmissionRate(0.f);
            p->setVisible(false);
            p->stopSystem();
        }
        return p;
    }
};

class $modify(UPPlayer, PlayerObject) {
    void activateStreak() {
        if (opt("no-trails")) return;
        PlayerObject::activateStreak();
    }
};

class $modify(UPObject, GameObject) {
    void addGlow(gd::string frame) {
        if (opt("no-glow")) return;
        GameObject::addGlow(frame);
    }
};
