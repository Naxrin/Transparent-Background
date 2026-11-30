#include <Geode/Geode.hpp>
//#include <Geode/loader/Dispatch.hpp>

// Geode 6 returns an asp::fs::Path from getConfigDir().
#include <asp/fs/fs.hpp>

using namespace geode::prelude;

const auto CONFIG = Mod::get()->getConfigDir();

const static std::vector<std::string> gauntletIndex = {
    "Fire", "Ice", "Poison", "Shadow", "Lava", "Bonus", "Chaos", "Demon", "Time",
    "Crystal", "Magic", "Spike", "Monster", "Doom", "Death", "Forest", "Rune", "Force",
    "Spooky", "Dragon", "Water", "Haunted", "Acid", "Witch", "Power", "Potion", "Snake",
    "Toxic", "Halloween", "Treasure", "Ghost", "Spider", "Gem", "Inferno", "Portal", "Strange",
    "Fantasy", "Christmas", "Surprise", "Mystery", "Cursed", "Cyborg", "Castle", "Grave", "Temple",
    "World", "Galaxy", "Universe", "Discord", "Split", "NCS I", "NCS II", "Space", "Cosmos",
    "Random", "Chance", "Future", "Utopia", "Cinema", "Love", // 2.208 addition
    "Duality", "Paradox" // 2.209 additions (GauntletType 0x3D / 0x3E)
};

static bool tryReplace(CCSprite* spr, std::string subFolder, std::string fileName) {
    std::string qtext = "";
    switch (CCDirector::sharedDirector()->getLoadedTextureQuality()) {
    case TextureQuality::kTextureQualityHigh:
        qtext = "-uhd";
        break;
    case TextureQuality::kTextureQualityMedium:
        qtext = "-hd";
        break;
    default:
        break;
    }
    auto p = CONFIG / subFolder / (fileName + qtext + ".png");
    // CONFIG is an asp::fs::Path (Geode 6), which does not convert to
    // std::filesystem::path, so ask asp instead of std::filesystem.
    if (!asp::fs::exists(p))
        return false;
    auto ref = CCSprite::create(p.string().c_str());
    if (!ref)
        return false;
    spr->setDisplayFrame(ref->displayFrame());

    // The replacement image has a different size than the texture the sprite
    // was originally scaled for, so rescale it to cover the window the same
    // way Geode's createLayerBG does (window size plus a small margin).
    auto winSize = CCDirector::sharedDirector()->getWinSize();
    auto size = spr->getContentSize();
    if (size.width > 0.f && size.height > 0.f) {
        spr->setScaleX((winSize.width + 10.f) / size.width);
        spr->setScaleY((winSize.height + 10.f) / size.height);
    }
    return true;
}

// Creates Geode's screen-covering background sprite, tints it white, tags it
// with the mod's background ID and adds it to `parent` at `zOrder`. Callers then
// point it at a saved image with tryReplace (which also rescales it).
static CCSprite* createCoveringBackground(CCNode* parent, int zOrder = -19) {
    auto bg = geode::createLayerBG();
    bg->setColor(ccc3(255, 255, 255));
    bg->setZOrder(zOrder);
    bg->setID("background"_spr);
    parent->addChild(bg);
    return bg;
}