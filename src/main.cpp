#include <Geode/Geode.hpp>
#include <Geode/modify/CCTouchDispatcher.hpp>
#include <Geode/ui/OverlayManager.hpp>

using namespace geode::prelude;

// Spawns your friend at `pos`, bounces him in, then fades him out.
static void popFriend(CCPoint const& pos) {
    auto mod = Mod::get();
    if (!mod->getSettingValue<bool>("enabled")) return;
    if (!mod->getSettingValue<bool>("in-levels") && PlayLayer::get()) return;

    auto spr = CCSprite::create("friend.png"_spr);
    if (!spr) return;

    auto winSize = CCDirector::get()->getWinSize();
    float sizeFrac = static_cast<float>(mod->getSettingValue<double>("size"));
    float duration = static_cast<float>(mod->getSettingValue<double>("duration"));
    float targetScale = (winSize.height * sizeFrac) / spr->getContentSize().height;

    spr->setPosition(pos);
    spr->setScale(0.f);
    spr->setRotation(static_cast<float>(rand() % 31 - 15)); // random tilt, -15..15 degrees

    spr->runAction(CCSequence::create(
        CCEaseBackOut::create(CCScaleTo::create(0.15f, targetScale)),
        CCDelayTime::create(duration),
        CCSpawn::create(
            CCFadeOut::create(0.2f),
            CCScaleTo::create(0.2f, targetScale * 1.15f),
            nullptr
        ),
        CCRemoveSelf::create(),
        nullptr
    ));

    // The overlay sits above every scene, so popups survive scene changes
    // and always draw on top.
    OverlayManager::get()->addChild(spr, 1000);
}

class $modify(FriendTouchDispatcher, CCTouchDispatcher) {
    void touches(CCSet* touches, CCEvent* event, unsigned int type) {
        CCTouchDispatcher::touches(touches, event, type);

        if (type != CCTOUCHBEGAN || !touches) return;
        if (auto touch = static_cast<CCTouch*>(touches->anyObject())) {
            popFriend(touch->getLocation());
        }
    }
};
