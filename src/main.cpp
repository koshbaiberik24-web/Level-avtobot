#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

struct BotInput {
    double time;
    bool down;
    int button;
};

static std::vector<BotInput> g_inputs;
static bool g_recording = true;
static size_t g_index = 0;

class $modify(BotPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;
        g_index = 0;
        return true;
    }

    void resetLevel() {
        PlayLayer::resetLevel();
        g_index = 0;
        if (g_recording) {
            g_inputs.clear();
        }
    }

    void handleButton(bool down, int button, bool isPlayer1) {
        if (g_recording && isPlayer1) {
            g_inputs.push_back({m_time, down, button});
        }
        PlayLayer::handleButton(down, button, isPlayer1);
    }

    void update(float dt) {
        PlayLayer::update(dt);
        if (!g_recording) {
            while (g_index < g_inputs.size() && g_inputs[g_index].time <= m_time) {
                auto input = g_inputs[g_index++];
                PlayLayer::handleButton(input.down, input.button, true);
            }
        }
    }

    void levelComplete() {
        PlayLayer::levelComplete();
        g_recording = false;
        Notification::create("Bot жазды! Енді қайта ойна", NotificationIcon::Success)->show();
    }
};
