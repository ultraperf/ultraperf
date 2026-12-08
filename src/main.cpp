#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/GameObject.hpp>

using namespace geode::prelude;

static bool opt(char const* k) { return Mod::get()->getSettingValue<bool>(k); }

class $modify(UPPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects)) return false;
        auto hide = [this](char const* id) {
            if (auto n = this->getChildByIDRecursive(id)) n->setVisible(false);
        };
        if (opt("no-ui")) {
            hide("progress-bar");
            hide("percentage-label");
        }
        if (opt("no-background")) hide("background");
        if (opt("no-ground")) hide("ground-layer");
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
    void addGlow(std::string frame) {
        if (opt("no-glow")) return;
        GameObject::addGlow(frame);
    }
};
