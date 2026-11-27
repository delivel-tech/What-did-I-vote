#include "Geode/cocos/sprite_nodes/CCSprite.h"
#include "Geode/ui/Popup.hpp"
#include <Geode/Geode.hpp>

using namespace geode::prelude;

class VoteInfoPopup : public Popup {
public:
    static VoteInfoPopup* create(bool isLiked) {
        auto ret = new VoteInfoPopup();
        if (ret && ret->init(isLiked)) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }

private:
    bool init(bool isLiked) {
        if (!Popup::init({160.f, 130.f})) return false;

        this->setTitle("You voted:");

        const char* textureString = isLiked ? "GJ_likesIcon_001.png" : "GJ_dislikesIcon_001.png";

        CCSprite* voteSprite = CCSprite::createWithSpriteFrameName(textureString);

        this->m_mainLayer->addChild(voteSprite);
        voteSprite->setPositionX(m_mainLayer->getContentWidth() / 2);
        voteSprite->setPositionY(m_mainLayer->getContentHeight() / 2 - 5.f);
        voteSprite->setScale(1.2f);

        return true;
    }
};