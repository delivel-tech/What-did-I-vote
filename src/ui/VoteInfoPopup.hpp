#include "Geode/cocos/sprite_nodes/CCSprite.h"
#include "Geode/ui/NineSlice.hpp"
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

        NineSlice* bg = NineSlice::create("square02_001.png");
        bg->setOpacity(100);
        bg->setContentSize({50.f, 50.f});
        bg->setPositionX(m_mainLayer->getContentWidth() / 2);
        bg->setPositionY(m_mainLayer->getContentHeight() / 2 - 5.f);

        this->m_mainLayer->addChild(bg);

        const char* textureString = isLiked ? "GJ_likesIcon_001.png" : "GJ_dislikesIcon_001.png";

        CCSprite* voteSprite = CCSprite::createWithSpriteFrameName(textureString);

        this->m_mainLayer->addChild(voteSprite);
        voteSprite->setPositionX(m_mainLayer->getContentWidth() / 2);
        
        // Dislike icon is a bit lower as a texture itself so for dislike icon I manually move it a bit
        // overall dont pay attention to my attempts to make cool ui LOL
        float posY = isLiked ? m_mainLayer->getContentHeight() / 2 - 5.f : m_mainLayer->getContentHeight() / 2;
        voteSprite->setPositionY(posY);
        voteSprite->setScale(1.2f);

        return true;
    }
};