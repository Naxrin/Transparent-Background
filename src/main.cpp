#include "head.hpp"

using namespace geode::prelude;

NineSlice* replaceNode(CCScale9Sprite* target, const char* sprite, GLubyte alpha) {
	auto pos = target->getPosition();
	auto size = target->getContentSize();
	auto z = target->getZOrder();
	auto id = target->getID();
	auto tag = target->getTag();

	target->removeFromParentAndCleanup(true);
	auto slice = NineSlice::create(sprite);

	slice->setPosition(pos);
	slice->setContentSize(size);
	slice->setZOrder(z);
	slice->setID(id);
	slice->setTag(tag);
	slice->setOpacity(alpha);
	slice->setColor(ccc3(0, 0, 0));

	return slice;

}

// temp design for ios
static bool framePromptAnswered() {
#if defined(GEODE_IS_IOS)
	return true;
#else
	return Mod::get()->getSavedValue<bool>("replace-notify", false);
#endif
}

#include <Geode/modify/MenuLayer.hpp>
class $modify(MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;
		if (Mod::get()->getSettingValue<bool>("BG") && Mod::get()->getSettingValue<bool>("menu-layer")) {
			auto bg = createCoveringBackground(this, -19);
			tryReplace(bg, "layers", "MenuLayer");
			// hide basegamelayer
			if (this->m_menuGameLayer)
				this->m_menuGameLayer->setVisible(false);
		}
		return true;
    }
};

#include <Geode/modify/LoadingLayer.hpp>
class $modify(LoadingLayer) {
    bool init(bool p) {
        if (!LoadingLayer::init(p)) return false;
		if (Mod::get()->getSettingValue<bool>("BG") && Mod::get()->getSettingValue<bool>("loading-layer")) {
			if (auto bg0 = this->getChildByID("bg-texture"))
				bg0->setVisible(false);
			auto bg = createCoveringBackground(this, -19);
			tryReplace(bg, "layers", "LoadingLayer");
		}
		return true;
    }
};

#include <Geode/modify/LevelSelectLayer.hpp>
class $modify(LevelSelectLayer) {
    bool init(int p) {
        if (!LevelSelectLayer::init(p)) return false;
		if (Mod::get()->getSettingValue<bool>("BG") && Mod::get()->getSettingValue<bool>("level-select-layer")) {
			if (auto bg0 = this->getChildByID("background"))
				bg0->setVisible(false);
			auto bg = createCoveringBackground(this, -19);
			tryReplace(bg, "layers", "LevelSelectLayer");
		}
		return true;
    }
};

#include <Geode/modify/CreatorLayer.hpp>
class $modify(CreatorLayer) {
    bool init() {
        if (!CreatorLayer::init()) return false;
		if (!Mod::get()->getSettingValue<bool>("BG")) return true;
		if (auto node = this->getChildByID("background"))
			if (auto bg = typeinfo_cast<CCSprite*>(node)) {
				tryReplace(bg, "layers", "CreatorLayer");
				bg->setColor(ccc3(255, 255, 255));
			}
		return true;
    }
};

#include <Geode/modify/GJGarageLayer.hpp>
class $modify(GJGarageLayer) {
    bool init() {
        if (!GJGarageLayer::init()) return false;
		if (!Mod::get()->getSettingValue<bool>("BG")) return true;
		if (auto node = this->getChildByID("background"))
			if (auto bg = typeinfo_cast<CCSprite*>(node)) {
				tryReplace(bg, "layers", "GJGarageLayer");
				bg->setColor(ccc3(255, 255, 255));
			}
		return true;
    }
};

#include <Geode/modify/EditLevelLayer.hpp>
class $modify(EditLevelLayer) {
    bool init(GJGameLevel* level) {
		if (!EditLevelLayer::init(level)) return false;
		// frame
		GLubyte alpha = framePromptAnswered() ? Mod::get()->getSettingValue<int64_t>("frame-opacity") : 144;

		if (Mod::get()->getSettingValue<bool>("replace-frames") || !framePromptAnswered()) {
			if (auto n = this->getChildByID("level-name-background"))
				this->addChild(replaceNode(static_cast<CCScale9Sprite*>(n), "square02b_001.png", alpha));

			if (auto n = this->getChildByID("description-background"))
				this->addChild(replaceNode(static_cast<CCScale9Sprite*>(n), "square02b_001.png", alpha));			
		} else {
			if (auto n = this->getChildByID("level-name-background")) {
				static_cast<CCScale9Sprite*>(n)->setOpacity(alpha);
				static_cast<CCScale9Sprite*>(n)->setColor(ccc3(0, 0, 0));
			}

			if (auto n = this->getChildByID("description-background")) {
				static_cast<CCScale9Sprite*>(n)->setOpacity(alpha);
				static_cast<CCScale9Sprite*>(n)->setColor(ccc3(0, 0, 0));
			}			
		}

		if (!Mod::get()->getSettingValue<bool>("BG")) return true;
		if (auto node = this->getChildByID("background"))
			if (auto bg = typeinfo_cast<CCSprite*>(node)) {
				if (!tryReplace(bg, "editor_levels", level->m_levelName))
					tryReplace(bg, "layers", "EditLevelLayer");
				bg->setColor(ccc3(255, 255, 255));
			}
			
		return true;
    }

// iOS has no binding address for onBack (Windows and macOS only), so this
// one-time prompt cannot be hooked there. macOS and Windows are unaffected.
#if !defined(GEODE_IS_IOS)
	void onBack(CCObject* sender) {
		if (!Mod::get()->setSavedValue("replace-notify", true))
			geode::createQuickPopup(
				"Where comes these black frames?",
				"Your Transparent Background mod removes the option of setting those frames invisible but instead, "
				"their colors are now black, and it's now optional to replace each of them with a NineSlice "
				"to avoid them from looking haunted, but it's slightly crash risky if you load mods that confict with this in the future. "
				"Their opacity values are also optional, here is 144/255 opacity as showcase,\n"
				"<cg>Click Yes please to keep your frames like such in case you are satisfied with such effect;</c>\n"
				"<cr>Or click No for now in case you hate game crash all the time (will directly hide frames).</c>",
				"No for now", "Yes please", 450.f,
				[this, sender] (FLAlertLayer*, bool yes) {
					Mod::get()->setSettingValue("replace-frames", yes);
					Mod::get()->setSettingValue("frame-opacity", 144 * yes);

					EditLevelLayer::onBack(sender);
				}
			);
		else
			EditLevelLayer::onBack(sender);
	}
#endif
};

#include <Geode/modify/LevelBrowserLayer.hpp>
class $modify(LevelBrowserLayer) {
    bool init(GJSearchObject* search) {
		if (!LevelBrowserLayer::init(search)) return false;
		if (!Mod::get()->getSettingValue<bool>("BG")) return true;
		if (auto node = this->getChildByID("background"))
			if (auto bg = typeinfo_cast<CCSprite*>(node)) {
				tryReplace(bg, "layers", "LevelBrowserLayer");
				bg->setColor(ccc3(255, 255, 255));
			}
		return true;
    }
};

#include <Geode/modify/LevelInfoLayer.hpp>
class $modify(LevelInfoLayer) {
    bool init(GJGameLevel* level, bool p1) {
		if (!LevelInfoLayer::init(level, p1)) return false;
		if (!Mod::get()->getSettingValue<bool>("BG")) return true;
		if (auto node = this->getChildByID("background"))
			if (auto bg = typeinfo_cast<CCSprite*>(node)) {
				bool isGauntlet = level->m_gauntletLevel || level->m_gauntletLevel2;
				bool isTimely = level->m_dailyID.value() > 0;

				// Priority: online_levels/<id> > entry/<category> > layers/LevelInfoLayer.
				// "layers" is the default for every level, so it has to be tried
				// for ordinary levels and whenever the category image is missing.
				bool levelApplied = tryReplace(bg, "online_levels", numToString(level->m_levelID.value()));
				if (!levelApplied) {
					bool categoryApplied = false;
					if (isGauntlet)
						categoryApplied = tryReplace(bg, "entry", "gauntlet");
					else if (isTimely)
						categoryApplied = tryReplace(bg, "entry", level->m_dailyID.value() > 2000000 ? "event" : (level->m_dailyID.value() > 1000000 ? "weekly" : "daily"));
					if (!categoryApplied)
						tryReplace(bg, "layers", "LevelInfoLayer");
				}
				bg->setColor(Mod::get()->getSettingValue<bool>("dark") && (isGauntlet || isTimely) ? ccc3(100, 100, 100): ccc3(255, 255, 255));				
			}
		
		return true;
    }

    void onPlay(cocos2d::CCObject* sender) {
        LevelInfoLayer::onPlay(sender);
		if (!Mod::get()->getSettingValue<bool>("Circles")) return;

		if (m_playSprite->getChildrenCount() >= 3) {
			auto sp0 = static_cast<CCSprite *>(m_playSprite->getChildren()->objectAtIndex(0));
			auto sp1 = static_cast<CCSprite *>(m_playSprite->getChildren()->objectAtIndex(1));
			auto sp2 = static_cast<CCSprite *>(m_playSprite->getChildren()->objectAtIndex(2));
			
			ccColor3B black = Mod::get()->getSettingValue<ccColor3B>("plate");
			ccColor3B white = Mod::get()->getSettingValue<ccColor3B>("circle");

			sp0->setColor(black);
			sp1->setColor(black);
			sp2->setColor(black);
			m_progressTimer->setColor(white);
		}
    }
};

#include <Geode/modify/LevelSearchLayer.hpp>
class $modify(LevelSearchLayer) {
    bool init(int p) {
		if (!LevelSearchLayer::init(p)) return false;

		// frames
		GLubyte alpha = framePromptAnswered() ? Mod::get()->getSettingValue<int64_t>("frame-opacity") : 144;

		if (Mod::get()->getSettingValue<bool>("replace-frames") || !framePromptAnswered()) {
			if (auto n = this->getChildByID("level-search-bg"))
				this->addChild(replaceNode(static_cast<CCScale9Sprite*>(n), "square02b_001.png", alpha));

			if (auto n = this->getChildByID("level-search-bar-bg"))
				this->addChild(replaceNode(static_cast<CCScale9Sprite*>(n), "square02b_small.png", alpha));

			if (auto n = this->getChildByID("quick-search-bg"))
				this->addChild(replaceNode(static_cast<CCScale9Sprite*>(n), "square02b_001.png", alpha));

			if (auto n = this->getChildByID("difficulty-filters-bg"))
				this->addChild(replaceNode(static_cast<CCScale9Sprite*>(n), "square02b_001.png", alpha));

			if (auto n = this->getChildByID("length-filters-bg"))
				this->addChild(replaceNode(static_cast<CCScale9Sprite*>(n), "square02b_001.png", alpha));			
		} else {
			if (auto n = this->getChildByID("level-search-bg")) {
				static_cast<CCScale9Sprite*>(n)->setOpacity(alpha);
				static_cast<CCScale9Sprite*>(n)->setColor(ccc3(0, 0, 0));
			}
			if (auto n = this->getChildByID("level-search-bar-bg")) {
				static_cast<CCScale9Sprite*>(n)->setOpacity(alpha);
				static_cast<CCScale9Sprite*>(n)->setColor(ccc3(0, 0, 0));
			}
			if (auto n = this->getChildByID("quick-search-bg")) {
				static_cast<CCScale9Sprite*>(n)->setOpacity(alpha);
				static_cast<CCScale9Sprite*>(n)->setColor(ccc3(0, 0, 0));
			}
			if (auto n = this->getChildByID("difficulty-filters-bg")) {
				static_cast<CCScale9Sprite*>(n)->setOpacity(alpha);
				static_cast<CCScale9Sprite*>(n)->setColor(ccc3(0, 0, 0));
			}
			if (auto n = this->getChildByID("length-filters-bg")) {
				static_cast<CCScale9Sprite*>(n)->setOpacity(alpha);
				static_cast<CCScale9Sprite*>(n)->setColor(ccc3(0, 0, 0));
			}
		}
		
		if (!Mod::get()->getSettingValue<bool>("BG")) return true;
		if (auto node = this->getChildByID("background"))
			if (auto bg = typeinfo_cast<CCSprite*>(node)) {
				tryReplace(bg, "layers", "LevelSearchLayer");
				bg->setColor(ccc3(255, 255, 255));				
			}

		return true;
    }
// iOS has no binding address for onBack (Windows and macOS only), so this
// one-time prompt cannot be hooked there. macOS and Windows are unaffected.
#if !defined(GEODE_IS_IOS)
	void onBack(CCObject* sender) {
		if (!Mod::get()->setSavedValue("replace-notify", true))
			geode::createQuickPopup(
				"Where comes these black frames?",
				"Your Transparent Background mod removes the option of setting those frames invisible but instead, "
				"their colors are now black, and it's now optional to replace each of them with a NineSlice "
				"to avoid them from looking haunted, but it's slightly crash risky if you load mods that confict with this in the future. "
				"Their opacity values are also optional, here is 144/255 opacity as showcase,\n"
				"<cg>Click Yes please to keep your frames like such in case you are satisfied with such effect;</c>\n"
				"<cr>Or click No for now in case you hate game crash all the time (will directly hide frames).</c>",
				"No for now", "Yes please", 450.f,
				[this, sender] (FLAlertLayer*, bool yes) {
					Mod::get()->setSettingValue("replace-frames", yes);
					Mod::get()->setSettingValue("frame-opacity", 144 * yes);

					LevelSearchLayer::onBack(sender);
				}
			);
		else
			LevelSearchLayer::onBack(sender);
	}
#endif
};

#include <Geode/modify/LeaderboardsLayer.hpp>
class $modify(LeaderboardsLayer) {
    bool init(LeaderboardType type, LeaderboardStat stat) {
		if (!LeaderboardsLayer::init(type, stat)) return false;
		if (!Mod::get()->getSettingValue<bool>("BG")) return true;
		if (auto node = this->getChildByID("background"))
			if (auto bg = typeinfo_cast<CCSprite*>(node)) {
				tryReplace(bg, "layers", "LeaderboardsLayer");
				bg->setColor(ccc3(255, 255, 255));				
			}

		return true;		
    }
};

#include <Geode/modify/LevelListLayer.hpp>
class $modify(LevelListLayer) {
    bool init(GJLevelList* list) {
		if (!LevelListLayer::init(list)) return false;
		if (!Mod::get()->getSettingValue<bool>("BG")) return true;
		if (auto node = this->getChildByID("background"))
			if (auto bg = typeinfo_cast<CCSprite*>(node)) {
				if (!tryReplace(bg, list->m_isEditable ? "editor-lists" : "online-lists", list->m_isEditable ? fmt::format("{}", list->m_listName) : numToString(list->m_listID)))
					tryReplace(bg, "layers", "LevelListLayer");
				bg->setColor(ccc3(255, 255, 255));				
			}
		return true;
    }
};

#include <Geode/modify/GauntletSelectLayer.hpp>
class $modify(GauntletSelectLayer) {
    bool init(int p) {
		if (!GauntletSelectLayer::init(p)) return false;
		if (!Mod::get()->getSettingValue<bool>("BG")) return true;
		if (auto node = this->getChildByID("background"))
			if (auto bg = typeinfo_cast<CCSprite*>(node)) {
				tryReplace(bg, "layers", "GauntletSelectLayer");
				bg->setColor(ccc3(255, 255, 255));				
			}

		return true;
    }
};

#include <Geode/modify/GauntletLayer.hpp>
class $modify(GauntletLayer) {
    bool init(GauntletType p) {
		if (!GauntletLayer::init(p)) return false;
		if (!Mod::get()->getSettingValue<bool>("BG") || !Mod::get()->getSettingValue<bool>("gauntlet-map")) return true;

		// Out of range escape. This has to happen before the game's own
		// background is hidden, otherwise we would leave the page with no
		// background at all.
		if ((int)p <= 0 || (int)p - 1 >= gauntletIndex.size())
			return true;

		if (auto bg0 = this->getChildByID("background"))
			bg0->setVisible(false);
		auto bg = createCoveringBackground(this, -19);

		if (!tryReplace(bg, "gauntlet", gauntletIndex[(int)p - 1]))
			tryReplace(bg, "layers", "GauntletLayer");

		return true;
    }
};