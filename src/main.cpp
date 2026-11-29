#include <Geode/Geode.hpp>
#include <Geode/modify/CCScheduler.hpp>
#include <Geode/modify/CCKeyboardDispatcher.hpp>

#ifdef GEODE_IS_WINDOWS
#include <Windows.h>
#endif

using namespace geode::prelude;

static bool s_upHeld = false;
static bool s_rightHeld = false;
static CCSprite* s_face = nullptr;

// Shows your friend's face over the whole screen while Up or Right is held.
static void updateFace() {
    bool show = (s_upHeld || s_rightHeld) && Mod::get()->getSettingValue<bool>("enabled");

    if (!s_face) {
        if (!show) return;
        s_face = CCSprite::create("friend.png"_spr);
        if (!s_face) return;
        s_face->retain(); // keep it alive across scene changes
        s_face->setAnchorPoint({0.f, 0.f});
    }

    if (show) {
        // Put him directly in whatever scene is running (menu, level, editor...),
        // on top of everything else in it.
        auto scene = CCDirector::get()->getRunningScene();
        if (!scene) return;
        if (s_face->getParent() != scene) {
            s_face->removeFromParentAndCleanup(false);
            scene->addChild(s_face, 999999);
        }

        // Stretch to fill the screen
        auto winSize = CCDirector::get()->getWinSize();
        auto size = s_face->getContentSize();
        s_face->setScaleX(winSize.width / size.width);
        s_face->setScaleY(winSize.height / size.height);
        s_face->setPosition({0.f, 0.f});
    }
    s_face->setVisible(show);
}

#ifdef GEODE_IS_WINDOWS

// On Windows, read the arrow keys straight from the OS every frame.
// This works even if GD or another mod (e.g. Click Between Frames)
// swallows the key presses during gameplay.
static bool gameWindowFocused() {
    DWORD pid = 0;
    GetWindowThreadProcessId(GetForegroundWindow(), &pid);
    return pid == GetCurrentProcessId();
}

class $modify(FriendScheduler, CCScheduler) {
    void update(float dt) {
        CCScheduler::update(dt);

        bool focused = gameWindowFocused();
        s_upHeld = focused && (GetAsyncKeyState(VK_UP) & 0x8000);
        s_rightHeld = focused && (GetAsyncKeyState(VK_RIGHT) & 0x8000);
        updateFace();
    }
};

#else

// Other platforms: listen to GD's keyboard events.
class $modify(FriendKeyboardDispatcher, CCKeyboardDispatcher) {
    bool dispatchKeyboardMSG(enumKeyCodes key, bool isKeyDown, bool isKeyRepeat, double timestamp) {
        if (key == KEY_Up) {
            s_upHeld = isKeyDown;
            updateFace();
        } else if (key == KEY_Right) {
            s_rightHeld = isKeyDown;
            updateFace();
        }
        return CCKeyboardDispatcher::dispatchKeyboardMSG(key, isKeyDown, isKeyRepeat, timestamp);
    }
};

#endif
