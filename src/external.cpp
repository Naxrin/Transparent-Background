#include "head.hpp"

#include <Geode/utils/string.hpp>
#include <Geode/modify/Field.hpp>
#include <arc/util/Typename.hpp>

// Dependencies are extracted either with their package layout (headers under
// include/) or with the headers at the dependency root. Accept both.
#if __has_include(<alphalaneous.alphas_geode_utils/include/ObjectModify.hpp>)
#include <alphalaneous.alphas_geode_utils/include/ObjectModify.hpp>
#elif __has_include(<alphalaneous.alphas_geode_utils/ObjectModify.hpp>)
#include <alphalaneous.alphas_geode_utils/ObjectModify.hpp>
#else
#error "alphalaneous.alphas_geode_utils headers were not found"
#endif

// hooks for interfaces provided by other mods

// Geode mod browser. The theme background (SwelvyBG or a custom theme) is
// hidden and our covering sprite is added above it.
class $nodeModify(ModsLayer) {
	void modify() {
		if (!Mod::get()->getSettingValue<bool>("BG") || !Mod::get()->getSettingValue<bool>("geode")) return;
		auto bg = geode::createLayerBG();
		tryReplace(bg, "layers", "geode.loader-ModsLayer");
		bg->setColor(ccc3(255, 255, 255));
		bg->setZOrder(-2);
		bg->setID("background"_spr);
		this->addChild(bg);
		if (auto swelvy = this->getChildByID("SwelvyBG"))
			swelvy->setVisible(false);
	}
};

// Texture Loader
class $nodeModify(PackSelectLayer) {
	void modify() {
		if (!Mod::get()->getSettingValue<bool>("BG")) return;
		if (auto node = this->getChildByID("background"))
			if (auto bg = typeinfo_cast<CCSprite*>(node)) {
				tryReplace(bg, "layers", "geode.texture_loader-PackSelectLayer");
				bg->setColor(ccc3(255, 255, 255));				
			}

	}
};

// Better Info: every page below hides its own "cvolton.betterinfo/background"
// node and receives a covering sprite instead (cover pattern).
class $nodeModify(CustomCreatorLayer) {
	void modify() {
		if (!Mod::get()->getSettingValue<bool>("BG") || !Mod::get()->getSettingValue<bool>("better-info")) return;
		auto bg = geode::createLayerBG();
		tryReplace(bg, "layers", "cvolton.bettterinfo-CustomCreatorLayer");
		bg->setColor(ccc3(255, 255, 255));
		bg->setZOrder(-2);
		bg->setID("background"_spr);
		this->addChild(bg);
		if (auto oribg = this->getChildByID("cvolton.betterinfo/background"))
			oribg->setVisible(false);
	}
};

class $nodeModify(DailyViewLayer) {
	void modify() {
		if (!Mod::get()->getSettingValue<bool>("BG") || !Mod::get()->getSettingValue<bool>("better-info")) return;
		auto bg = geode::createLayerBG();
		tryReplace(bg, "layers", "cvolton.bettterinfo-DailyViewLayer");
		bg->setColor(ccc3(255, 255, 255));
		bg->setZOrder(-2);
		bg->setID("background"_spr);
		this->addChild(bg);
		if (auto oribg = this->getChildByID("cvolton.betterinfo/background"))
			oribg->setVisible(false);
	}
};

class $nodeModify(LevelSearchViewLayer) {
	void modify() {
		if (!Mod::get()->getSettingValue<bool>("BG") || !Mod::get()->getSettingValue<bool>("better-info")) return;
		auto bg = geode::createLayerBG();
		tryReplace(bg, "layers", "cvolton.bettterinfo-LevelSearchViewLayer");
		bg->setColor(ccc3(255, 255, 255));
		bg->setZOrder(-2);
		bg->setID("background"_spr);
		this->addChild(bg);
		if (auto oribg = this->getChildByID("cvolton.betterinfo/background"))
			oribg->setVisible(false);
	}
};

class $nodeModify(LeaderboardViewLayer) {
	void modify() {
		if (!Mod::get()->getSettingValue<bool>("BG") || !Mod::get()->getSettingValue<bool>("better-info")) return;
		auto bg = geode::createLayerBG();
		tryReplace(bg, "layers", "cvolton.bettterinfo-LeaderboardViewLayer");
		bg->setColor(ccc3(255, 255, 255));
		bg->setZOrder(-2);
		bg->setID("background"_spr);
		this->addChild(bg);
		if (auto oribg = this->getChildByID("cvolton.betterinfo/background"))
			oribg->setVisible(false);
	}
};

class $nodeModify(RewardGroupLayer) {
	void modify() {
		if (!Mod::get()->getSettingValue<bool>("BG") || !Mod::get()->getSettingValue<bool>("better-info")) return;
		auto bg = geode::createLayerBG();
		tryReplace(bg, "layers", "cvolton.bettterinfo-RewardGroupLayer");
		bg->setColor(ccc3(255, 255, 255));
		bg->setZOrder(-2);
		bg->setID("background"_spr);
		this->addChild(bg);
		if (auto oribg = this->getChildByID("cvolton.betterinfo/background"))
			oribg->setVisible(false);
	}
};

class $nodeModify(RewardViewLayer) {
	void modify() {
		if (!Mod::get()->getSettingValue<bool>("BG") || !Mod::get()->getSettingValue<bool>("better-info")) return;
		auto bg = geode::createLayerBG();
		tryReplace(bg, "layers", "cvolton.bettterinfo-RewardViewLayer");
		bg->setColor(ccc3(255, 255, 255));
		bg->setZOrder(-2);
		bg->setID("background"_spr);
		this->addChild(bg);
		if (auto oribg = this->getChildByID("cvolton.betterinfo/background"))
			oribg->setVisible(false);
	}
};

// GD Utils: this page does not assign IDs to its sprites, so the first
// CCSprite child is the background and its texture is replaced in place.
class $nodeModify(MoreLeaderboards) {
	void modify() {
		if (!Mod::get()->getSettingValue<bool>("BG") || !Mod::get()->getSettingValue<bool>("gd-utils")) return;
		if (auto bg = this->getChildByType<CCSprite>(0)) {
			tryReplace(bg, "layers", "gdutilsdevs.gdutils-MoreLeaderboards");
			bg->setColor(ccc3(255, 255, 255));		
		}
	}
};

// Globed: the level list page has several sprites, its background is the
// second CCSprite child. Other Globed pages own a "background" node with an
// ID and are handled by the cover pattern above.
class $nodeModify(GlobedLevelListLayer) {
	void modify() {
		if (!Mod::get()->getSettingValue<bool>("BG")) return;
		if (auto bg = this->getChildByType<CCSprite>(1)) {
			tryReplace(bg, "layers", "dankmeme.globed2-GlobedLevelListLayer");
			bg->setColor(ccc3(255, 255, 255));			
		}
	}
};

class $nodeModify(GlobedMenuLayer) {
	void modify() {
		if (!Mod::get()->getSettingValue<bool>("BG") || !Mod::get()->getSettingValue<bool>("globed")) return;
		auto bg = geode::createLayerBG();
		tryReplace(bg, "layers", "dankmeme.globed2-GlobedMenuLayer");
		bg->setColor(ccc3(255, 255, 255));
		bg->setZOrder(-2);
		bg->setID("background"_spr);
		this->addChild(bg);
		if (auto oribg = this->getChildByID("background"))
			oribg->setVisible(false);
	}
};

class $nodeModify(GlobedServersLayer) {
	void modify() {
		if (!Mod::get()->getSettingValue<bool>("BG") || !Mod::get()->getSettingValue<bool>("globed")) return;
		auto bg = geode::createLayerBG();
		tryReplace(bg, "layers", "dankmeme.globed2-GlobedServersLayer");
		bg->setColor(ccc3(255, 255, 255));
		bg->setZOrder(-2);
		bg->setID("background"_spr);
		this->addChild(bg);
		if (auto oribg = this->getChildByID("background"))
			oribg->setVisible(false);
	}
};

class $nodeModify(GlobedSettingsLayer) {
	void modify() {
		if (!Mod::get()->getSettingValue<bool>("BG")) return;
		if (auto node = this->getChildByID("background"))
			if (auto bg = typeinfo_cast<CCSprite*>(node)) {
				tryReplace(bg, "layers", "dankmeme.globed2-GlobedSettingsLayer");
				bg->setColor(ccc3(255, 255, 255));				
			}

	}
};

// GDPS switcher
class $nodeModify(ServerSwitchLayer) {
	void modify() {
		if (!Mod::get()->getSettingValue<bool>("BG")) return;
		if (auto node = this->getChildByID("background"))
			if (auto bg = typeinfo_cast<CCSprite*>(node)) {
				tryReplace(bg, "layers", "km7dev.gdps-switcher-ServerSwitchLayer");
				bg->setColor(ccc3(255, 255, 255));				
			}

	}
};

// GDPS Hub
class $nodeModify(GDPSHubLayer) {
	void modify() {
		if (!Mod::get()->getSettingValue<bool>("BG") || !Mod::get()->getSettingValue<bool>("gdps-hub")) return;
	        auto bg = geode::createLayerBG();
			tryReplace(bg, "layers", "lblazen.gdps_hub-GDPSHubLayer");
	        bg->setColor(ccc3(255, 255, 255));
	        bg->setZOrder(-2);
			bg->setID("background"_spr);
	        this->addChild(bg);
	        if (auto oribg = this->getChildByID("background"))
	        	oribg->setVisible(false);
		if (auto oribg = this->getChildByID("swelvy-node"))
            		oribg->setVisible(false);
	}
};

// GDDP integration
class $nodeModify(DPLayer) {
	void modify() {
		if (!Mod::get()->getSettingValue<bool>("BG")) return;
		if (auto node = this->getChildByID("bg"))
			if (auto bg = typeinfo_cast<CCSprite*>(node)) {
				tryReplace(bg, "layers", "minemaker0430.gddp_integration-DPLayer");
				bg->setColor(ccc3(255, 255, 255));				
			}
	}
};

class $nodeModify(DPListLayer) {
	void modify() {
		if (!Mod::get()->getSettingValue<bool>("BG")) return;
		if (auto node = this->getChildByID("bg"))
			if (auto bg = typeinfo_cast<CCSprite*>(node)) {
				tryReplace(bg, "layers", "minemaker0430.gddp_integration-DPListLayer");
				bg->setColor(ccc3(255, 255, 255));				
			}

	}
};

class $nodeModify(DPSearchLayer) {
	void modify() {
		if (!Mod::get()->getSettingValue<bool>("BG")) return;
		if (auto node = this->getChildByID("bg"))
			if (auto bg = typeinfo_cast<CCSprite*>(node)) {
				tryReplace(bg, "layers", "minemaker0430.gddp_integration-DPSearchLayer");
				bg->setColor(ccc3(255, 255, 255));				
			}

	}
};

class $nodeModify(RecommendedLayer) {
	void modify() {
		if (!Mod::get()->getSettingValue<bool>("BG")) return;
		if (auto node = this->getChildByID("bg"))
			if (auto bg = typeinfo_cast<CCSprite*>(node)) {
				tryReplace(bg, "layers", "minemaker0430.gddp_integration-RecommendedLayer");
				bg->setColor(ccc3(255, 255, 255));				
			}
	}
};

class $nodeModify(RouletteSafeLayer) {
	void modify() {
		if (!Mod::get()->getSettingValue<bool>("BG")) return;
		if (auto node = this->getChildByID("bg"))
			if (auto bg = typeinfo_cast<CCSprite*>(node)) {
				tryReplace(bg, "layers", "minemaker0430.gddp_integration-RouletteSafeLayer");
				bg->setColor(ccc3(255, 255, 255));				
			}
	}
};

// Garage Plus
class $nodeModify(GPFeedbackLayer) {
	void modify() {
		if (!Mod::get()->getSettingValue<bool>("BG") || !Mod::get()->getSettingValue<bool>("garage-plus")) return;
		auto bg = geode::createLayerBG();
		tryReplace(bg, "layers", "omgrod.garage_plus-GPFeedbackLayer");
		bg->setColor(ccc3(255, 255, 255));
		bg->setZOrder(-2);
		bg->setID("background"_spr);
		this->addChild(bg);
		if (auto oribg = this->getChildByID("menu")->getChildByID("background"))
			oribg->setVisible(false);
	}
};

class $nodeModify(GPKofiLayer) {
	void modify() {
		if (!Mod::get()->getSettingValue<bool>("BG") || !Mod::get()->getSettingValue<bool>("garage-plus")) return;
		auto bg = geode::createLayerBG();
		tryReplace(bg, "layers", "omgrod.garage_plus-GPKofiLayer");
		bg->setColor(ccc3(255, 255, 255));
		bg->setZOrder(-2);
		bg->setID("background"_spr);
	        this->addChild(bg);
	        if (auto oribg = this->getChildByID("background"))
	            oribg->setVisible(false);
	}
};

// Texture Workshop
class $nodeModify(TextureWorkshopLayer) {
	void modify() {
		if (!Mod::get()->getSettingValue<bool>("BG") || !Mod::get()->getSettingValue<bool>("texture-workshop")) return;
		auto bg = geode::createLayerBG();
		tryReplace(bg, "layers", "uproxide.textures-TextureWorkshopLayer");
		bg->setColor(ccc3(255, 255, 255));
		bg->setZOrder(-2);
		bg->setID("background"_spr);
		this->addChild(bg);
		if (auto oribg = this->getChildByID("background"))
			oribg->setVisible(false);
	}
};

// Integrated Demonlist
class $nodeModify(IDListLayer) {
	void modify() {
		if (!Mod::get()->getSettingValue<bool>("BG")) return;
		if (auto node = this->getChildByID("background"))
			if (auto bg = typeinfo_cast<CCSprite*>(node)) {
				tryReplace(bg, "layers", "hiimjustin000.integrated_demonlist-IDListLayer");
				bg->setColor(ccc3(255, 255, 255));				
			}
	}
};

class $nodeModify(IDPackLayer) {
	void modify() {
		if (!Mod::get()->getSettingValue<bool>("BG")) return;
		if (auto node = this->getChildByID("background"))
			if (auto bg = typeinfo_cast<CCSprite*>(node)) {
				tryReplace(bg, "layers", "hiimjustin000.integrated_demonlist-IDPackLayer");
				bg->setColor(ccc3(255, 255, 255));				
			}
	}
};

// GDCP challenge
class $nodeModify(GDCPListLayer) {
	void modify() {
		if (!Mod::get()->getSettingValue<bool>("BG")) return;
		if (auto node = this->getChildByID("background"))
			if (auto bg = typeinfo_cast<CCSprite*>(node)) {
				tryReplace(bg, "layers", "gdcpteam.challenge-list-GDCPListLayer");
				bg->setColor(ccc3(255, 255, 255));				
			}
	}
};

// Better Achievements
class $nodeModify(BetterAchievementLayer) {
	void modify() {
		if (!Mod::get()->getSettingValue<bool>("BG")) return;
		if (auto node = this->getChildByID("content-background"))
			if (auto bg = typeinfo_cast<CCSprite*>(node)) {
				tryReplace(bg, "layers", "limegradient.betterachievements-BetterAchievementLayer");
				bg->setColor(ccc3(255, 255, 255));				
			}
	}
};

// Newgrounds Explorer
class $nodeModify(NewgroundsBrowserLayer) {
	void modify() {
		if (!Mod::get()->getSettingValue<bool>("BG")) return;
		if (auto node = this->getChildByID("background"))
		if (auto bg = typeinfo_cast<CCSprite*>(node)) {
			tryReplace(bg, "layers", "thesillydoggo.newgrounds_explorer-NewgroundsBrowserLayer");
			bg->setColor(ccc3(255, 255, 255));			
		}
	}
};

// Same as GD Utils, its background is the first CCSprite child without an ID.
class $nodeModify(SecretLayer6R) {
	void modify() {
		if (!Mod::get()->getSettingValue<bool>("BG")) return;
		if (auto bg = this->getChildByType<CCSprite>(0)) {
			tryReplace(bg, "layers", "timestepyt.secretlayer6-SecretLayer6R");
			bg->setColor(ccc3(255, 255, 255));			
		}
	}
};