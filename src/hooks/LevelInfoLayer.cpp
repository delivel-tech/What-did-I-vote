#include <Geode/Enums.hpp>
#include <Geode/Geode.hpp>
#include <Geode/binding/GameLevelManager.hpp>
#include "../ui/VoteInfoPopup.hpp"

#include <Geode/modify/LevelInfoLayer.hpp>

using namespace geode::prelude;

class $modify(VoteInfoLayer, LevelInfoLayer) {
    bool init(GJGameLevel* level, bool challenge) {
        if (!LevelInfoLayer::init(level, challenge)) return false;

        if (this->m_likeBtn) this->m_likeBtn->setEnabled(true);

        return true;
    }

    void onLike(CCObject* sender) {
        bool liked = GameLevelManager::get()->hasLikedItem(
            LikeItemType::Level,
            this->m_level->m_levelID,
            true,
            0
        );

        bool disliked = GameLevelManager::get()->hasLikedItem(
            LikeItemType::Level,
            this->m_level->m_levelID,
            false,
            0
        );

        bool voted = liked || disliked;

        if (voted) {
            VoteInfoPopup::create(liked)->show();
        } else {
            LevelInfoLayer::onLike(sender);
        }
    }

    void likedItem(LikeItemType type, int id, bool liked) {
        LevelInfoLayer::likedItem(type, id, liked);
        if (this->m_likeBtn) this->m_likeBtn->setEnabled(true);
    }
};