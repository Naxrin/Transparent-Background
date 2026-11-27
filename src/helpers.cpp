#include "head.hpp"

#include <algorithm>
#include <cctype>
#include <utility>

using namespace geode::prelude;

// Implementations of the shared helpers declared in head.hpp.

asp::fs::Path const& configDir() {
    static asp::fs::Path const dir = Mod::get()->getConfigDir();
    return dir;
}

bool already_has_menu = false; // the menu is launched

extern std::vector<std::string> const gauntletIndex = {
    "Fire", "Ice", "Poison", "Shadow", "Lava", "Bonus", "Chaos", "Demon", "Time",
    "Crystal", "Magic", "Spike", "Monster", "Doom", "Death", "Forest", "Rune", "Force",
    "Spooky", "Dragon", "Water", "Haunted", "Acid", "Witch", "Power", "Potion", "Snake",
    "Toxic", "Halloween", "Treasure", "Ghost", "Spider", "Gem", "Inferno", "Portal", "Strange",
    "Fantasy", "Christmas", "Surprise", "Mystery", "Cursed", "Cyborg", "Castle", "Grave", "Temple",
    "World", "Galaxy", "Universe", "Discord", "Split", "NCS I", "NCS II", "Space", "Cosmos",
    "Random", "Chance", "Future", "Utopia", "Cinema", "Love", "Duality", "Paradox" // addition
};

// ---------------------------------------------------------------------------
// saved.json helpers
// ---------------------------------------------------------------------------

std::string normalizePathString(std::string path) {
    std::replace(path.begin(), path.end(), '\\', '/');
    return path;
}

// stored relative to the config folder without a root marker
std::string pathToSaved(asp::fs::Path const& path) {
    if (path.empty())
        return "";

    if (auto rel = path.lexicallyRelative(configDir()); rel && !rel->empty()) {
        auto relString = normalizePathString(rel->string());
        if (!relString.starts_with(".."))
            return relString;
    }

    return normalizePathString(path.string());
}

std::string canonicalSavedPath(std::string const& saved) {
    auto normalized = normalizePathString(saved);
    if (normalized.starts_with("config/"))
        return normalized.substr(7);
    if (normalized.starts_with("~/"))
        return normalized.substr(2);
    return normalized;
}

asp::fs::Path savedToPath(std::string const& saved) {
    if (saved.empty())
        return {};

    auto normalized = normalizePathString(saved);
    if (normalized.starts_with("config/"))
        return configDir() / normalized.substr(7);
    if (normalized.starts_with("~/"))
        return configDir() / normalized.substr(2);

    asp::fs::Path path{normalized};
    if (path.isRelative())
        return configDir() / normalized;
    return path;
}

std::string pathForDisplay(std::string const& saved) {
    return canonicalSavedPath(saved);
}

// Kept for call sites that predate the switch to plain relative paths; the
// canonical form no longer has a root marker.
std::string displayPathWithoutRoot(std::string const& saved) {
    return pathForDisplay(saved);
}

// Background names are limited to 30 characters cutting the tail.
std::string truncateName(std::string name, size_t maxLength) {
    if (name.size() > maxLength)
        name.resize(maxLength);
    return name;
}

// Texture names are shown without their .png suffix
std::string displayFileName(std::string const& fileName) {
    if (fileName.size() > 4) {
        auto tail = fileName.substr(fileName.size() - 4);
        std::transform(tail.begin(), tail.end(), tail.begin(),
            [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        if (tail == ".png")
            return truncateName(fileName.substr(0, fileName.size() - 4));
    }
    return truncateName(fileName);
}

// Editor levels and lists have no IDs in the base game, so "cvolton.level-id-api"
// optionally provides stable ones. It exports its API through Geode events, so
// no build-time dependency is required: the first call looks the exported
// function pointer up in the global event center and caches it. If the API mod
// is not installed (or the lookup fails), 0 is returned and the callers below
// fall back to a prefixed name key.
//
// `autoAssign` asks the API to create an ID for a level/list that does not have
// one yet; pass false when only looking up existing data (e.g. during deletion).
int getEditorLevelID(GJGameLevel* level, bool autoAssign) {
    if (!level)
        return 0;

    static auto api = geode::geode_internal::callEventExportListener<
        int (*)(GJGameLevel*, bool)
    >("cvolton.level-id-api/getID-level-autoAssign");
    if (!api)
        return 0;
    return api(level, autoAssign);
}

int getEditorListID(GJLevelList* list, bool autoAssign) {
    if (!list)
        return 0;

    static auto api = geode::geode_internal::callEventExportListener<
        int (*)(GJLevelList*, bool)
    >("cvolton.level-id-api/getID-list-autoAssign");
    if (!api)
        return 0;
    return api(list, autoAssign);
}

// An editor level is either flagged editable or registered in LocalLevelManager.
// Online / saved levels are not in that manager, so they keep using their
// online level ID instead of an editor ID.
bool isEditorLevel(GJGameLevel* level) {
    if (!level)
        return false;
    if (level->m_isEditable)
        return true;

    auto manager = LocalLevelManager::sharedState();
    if (!manager || !manager->m_localLevels)
        return false;

    for (auto entry : CCArrayExt<GJGameLevel*>(manager->m_localLevels)) {
        if (entry == level)
            return true;
    }
    return false;
}

// Saved background key of a level:
//   online / saved level -> "le-<onlineID>"
//   editor level         -> "le-<editorID>" (or "le-n:<name>" without the API)
// The prefix keeps level, list and gauntlet keys apart in the flat saved map.
std::string levelBackgroundKey(GJGameLevel* level, bool autoAssign) {
    if (!level)
        return "";

    if (isEditorLevel(level)) {
        int id = getEditorLevelID(level, autoAssign);
        if (id != 0)
            return "le-" + numToString(id);
        if (!level->m_levelName.empty())
            return "le-n:" + level->m_levelName;
        return "";
    }

    auto id = level->m_levelID.value();
    return id > 0 ? "le-" + numToString(id) : "";
}

// Saved background key of a list: "li-<listID>" for online lists and
// "li-<editorID>" for editable lists. Same fallback rules as levels.
std::string listBackgroundKey(GJLevelList* list, bool autoAssign) {
    if (!list)
        return "";

    if (list->m_isEditable) {
        int id = getEditorListID(list, autoAssign);
        if (id != 0)
            return "li-" + numToString(id);
        if (!list->m_listName.empty())
            return "li-n:" + list->m_listName;
        return "";
    }

    return list->m_listID != 0 ? "li-" + numToString(list->m_listID) : "";
}

// Gauntlet map keys are stored as "g-<lowercase map name>", e.g. "g-fire".
std::string gauntletBackgroundKey(std::string mapName) {
    std::transform(mapName.begin(), mapName.end(), mapName.begin(),
        [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return "g-" + mapName;
}

// The "backgrounds" map is the heart of saved.json: it maps an interface key
// to the relative path of the image that interface should show. Keys are
// layer names ("LevelInfoLayer"), category names ("daily", "gauntlet"),
// per-level/list IDs ("le-123", "li-45") or gauntlet map keys ("g-fire").
std::map<std::string, std::string> getSavedBackgrounds() {
    return Mod::get()->getSavedValue<std::map<std::string, std::string>>("backgrounds");
}

// Saved image for one key; an empty string means "default background".
std::string getSavedBackground(std::string_view key) {
    auto backgrounds = getSavedBackgrounds();
    if (auto it = backgrounds.find(std::string(key)); it != backgrounds.end())
        return it->second;
    return "";
}

// Records the image for one key. Callers still have to saveData().
void setSavedBackground(std::string_view key, std::string const& path) {
    auto backgrounds = getSavedBackgrounds();
    backgrounds[std::string(key)] = path;
    Mod::get()->setSavedValue("backgrounds", backgrounds);
}

// Erases the entry entirely instead of leaving an empty value behind.
void removeSavedBackground(std::string_view key) {
    auto backgrounds = getSavedBackgrounds();
    if (backgrounds.erase(std::string(key)) > 0)
        Mod::get()->setSavedValue("backgrounds", backgrounds);
}

// How many interfaces currently use `savedPath` as their background. Used by
// the replacement popup to decide whether a missing image's entry is now
// unused and can be removed.
int countSavedBackgroundUsage(std::string const& savedPath) {
    auto canonical = canonicalSavedPath(savedPath);
    int count = 0;
    for (auto const& [key, value] : getSavedBackgrounds()) {
        if (canonicalSavedPath(value) == canonical)
            ++count;
    }
    return count;
}

// Hands every saved background that points at `fromSaved` over to `toSaved`.
// Returns the number of interface entries that were rewritten; the caller is
// responsible for saveData() so a batch of changes lands in one write.
int replaceSavedBackgroundUsage(
    std::string const& fromSaved,
    std::string const& toSaved
) {
    auto from = canonicalSavedPath(fromSaved);
    auto backgrounds = getSavedBackgrounds();

    int changed = 0;
    for (auto& [key, value] : backgrounds) {
        if (canonicalSavedPath(value) == from) {
            value = toSaved;
            ++changed;
        }
    }

    if (changed > 0)
        Mod::get()->setSavedValue("backgrounds", backgrounds);
    return changed;
}

// User-assigned display names. The mapping is stored in saved.json only
std::map<std::string, std::string> getDisplayNames() {
    auto stored = Mod::get()->getSavedValue<std::map<std::string, std::string>>(
        "display-names"
    );
    std::map<std::string, std::string> names;
    for (auto const& [key, value] : stored)
        names[canonicalSavedPath(key)] = value;
    return names;
}

std::string getDisplayName(std::string const& savedPath) {
    auto canonical = canonicalSavedPath(savedPath);
    auto names = getDisplayNames();
    if (auto it = names.find(canonical); it != names.end())
        return truncateName(it->second);
    return "";
}

void setDisplayName(std::string const& savedPath, std::string const& name) {
    auto canonical = canonicalSavedPath(savedPath);
    auto names = getDisplayNames();
    if (name.empty())
        names.erase(canonical);
    else
        names[canonical] = truncateName(name);
    Mod::get()->setSavedValue("display-names", names);
}

// Favorites are canonicalized on read for the same backwards-compatibility
// reason as display names.
std::vector<std::string> getFavorites() {
    auto list = Mod::get()->getSavedValue<std::vector<std::string>>("favorites");
    for (auto& entry : list)
        entry = canonicalSavedPath(entry);
    return list;
}

// Favorites are a plain list of canonical image paths; the picker's heart
// filter only shows entries from this list.
bool isFavorite(std::string const& savedPath) {
    auto canonical = canonicalSavedPath(savedPath);
    auto list = getFavorites();
    return std::any_of(list.begin(), list.end(), [&](auto const& entry) {
        return canonicalSavedPath(entry) == canonical;
    });
}

// Adds or removes the image from the favorites list.
void setFavorite(std::string const& savedPath, bool favorite) {
    auto canonical = canonicalSavedPath(savedPath);
    auto list = getFavorites();
    auto it = std::find_if(list.begin(), list.end(), [&](auto const& entry) {
        return canonicalSavedPath(entry) == canonical;
    });

    if (favorite && it == list.end()) {
        list.push_back(canonical);
        Mod::get()->setSavedValue("favorites", list);
    }
    else if (!favorite && it != list.end()) {
        list.erase(it);
        Mod::get()->setSavedValue("favorites", list);
    }
}

// Flips the favorite state and returns the new value.
bool toggleFavorite(std::string const& savedPath) {
    bool favorite = !isFavorite(savedPath);
    setFavorite(savedPath, favorite);
    return favorite;
}

// background helpers
std::string textureQualitySuffix() {
    switch (CCDirector::sharedDirector()->getLoadedTextureQuality()) {
    case TextureQuality::kTextureQualityHigh:
        return "-uhd";
    case TextureQuality::kTextureQualityMedium:
        return "-hd";
    default:
        return "";
    }
}

bool isImagePath(asp::fs::Path const& path) {
    auto ext = path.extension();
    if (!ext)
        return false;

    std::string lowered(ext->data(), ext->size());
    std::transform(lowered.begin(), lowered.end(), lowered.begin(),
        [](unsigned char c) { return static_cast<char>(std::tolower(c)); });

    return lowered == "png" || lowered == "jpg" || lowered == "jpeg" ||
           lowered == "bmp" || lowered == "webp" || lowered == "gif";
}

// Remembers which interface filename / class a background sprite belongs to,
// so the picker can save the choice under the same key the hooks look up.
std::string backgroundTag(CCSprite* spr) {
    if (!spr)
        return "";
    if (auto obj = spr->getUserObject("layer-key"_spr))
        if (auto str = typeinfo_cast<CCString*>(obj))
            return str->getCString();
    return "";
}

void setBackgroundTag(CCSprite* spr, std::string const& key) {
    if (spr)
        spr->setUserObject("layer-key"_spr, CCString::create(key));
}

std::string backgroundKeyFor(CCSprite* spr, std::string const& fallback) {
    if (auto tag = backgroundTag(spr); !tag.empty())
        return tag;

    if (spr) {
        // walk up to the topmost node that is still inside the running scene
        CCNode* node = spr->getParent();
        while (node && node->getParent() && !typeinfo_cast<CCScene*>(node->getParent()))
            node = node->getParent();

        if (node && typeinfo_cast<CCLayer*>(node)) {
            std::string name{geode::cocos::getObjectName(node)};
            if (!name.empty() && !name.starts_with("CC"))
                return name;
        }
    }

    return fallback;
}

// Remembers how a background sprite looked before this mod replaced its frame,
// so the picker can switch back to the default when the applied one is toggled
// off.
BackgroundSnapshot* BackgroundSnapshot::capture(cocos2d::CCSprite* spr) {
    auto snapshot = new BackgroundSnapshot();
    if (spr) {
        snapshot->frame = spr->displayFrame();
        snapshot->scaleX = spr->getScaleX();
        snapshot->scaleY = spr->getScaleY();
        snapshot->position = spr->getPosition();
        snapshot->color = spr->getColor();
    }
    snapshot->autorelease();
    return snapshot;
}

void rememberDefaultBackground(cocos2d::CCSprite* spr) {
    if (!spr || spr->getUserObject("default-background"_spr))
        return;
    spr->setUserObject("default-background"_spr, BackgroundSnapshot::capture(spr));
}

// ---------------------------------------------------------------------------
// main menu animated background
// ---------------------------------------------------------------------------

// MenuGameLayer draws the animated main-menu background and also handles taps
// on it (making the icon jump). Simply hiding it is not enough: the main menu
// can end up with visible but unresponsive buttons. Keep the layer alive
// underneath our covering background and cut its touch input instead; the
// original z-order is remembered for revealMenuGameLayer.
void coverMenuGameLayer(cocos2d::CCNode* layer) {
    auto menu = typeinfo_cast<MenuLayer*>(layer);
    if (!menu || !menu->m_menuGameLayer)
        return;

    auto gameLayer = menu->m_menuGameLayer;
    // Store the original z-order once; its presence also marks the layer as
    // covered for revealMenuGameLayer.
    if (!gameLayer->getUserObject("menu-game-z"_spr)) {
        gameLayer->setUserObject(
            "menu-game-z"_spr, cocos2d::CCInteger::create(gameLayer->getZOrder())
        );
    }

    gameLayer->setVisible(true);
    gameLayer->setTouchEnabled(false);
    // MenuLayer's covering background is added at z = -19.
    gameLayer->setZOrder(-20);
}

// Undoes coverMenuGameLayer once our covering background is removed: the
// animated background gets its original z-order and touch input back.
void revealMenuGameLayer(cocos2d::CCNode* layer) {
    auto menu = typeinfo_cast<MenuLayer*>(layer);
    if (!menu || !menu->m_menuGameLayer)
        return;

    auto gameLayer = menu->m_menuGameLayer;
    auto stored = gameLayer->getUserObject("menu-game-z"_spr);
    if (!stored)
        return;

    if (auto number = typeinfo_cast<cocos2d::CCInteger*>(stored))
        gameLayer->setZOrder(number->getValue());
    gameLayer->setUserObject("menu-game-z"_spr, nullptr);

    gameLayer->setVisible(true);
    gameLayer->setTouchEnabled(true);
}

// Background switches fade out, swap, then fade back in. Both halves take
// 0.2 seconds.

// Runs `apply` on the sprite halfway through a fade-out / fade-in pair. The
// final opacity is remembered on the sprite so two quick switches do not end
// with an invisible background.
void runBackgroundFade(cocos2d::CCSprite* spr, std::function<void()> apply) {
    if (!spr) {
        if (apply)
            apply();
        return;
    }

    GLubyte targetOpacity = spr->getOpacity();
    if (auto stored = spr->getUserObject("fade-opacity"_spr))
        if (auto number = typeinfo_cast<cocos2d::CCInteger*>(stored))
            targetOpacity = static_cast<GLubyte>(number->getValue());

    if (!spr->isRunning() || !apply) {
        if (apply)
            apply();
        return;
    }

    spr->setUserObject("fade-opacity"_spr, cocos2d::CCInteger::create(targetOpacity));
    spr->stopActionByTag(BACKGROUND_FADE_TAG);

    auto sequence = cocos2d::CCSequence::create(
        cocos2d::CCFadeTo::create(BACKGROUND_FADE_TIME, 0),
        geode::cocos::CallFuncExt::create(std::move(apply)),
        cocos2d::CCFadeTo::create(BACKGROUND_FADE_TIME, targetOpacity),
        nullptr
    );
    sequence->setTag(BACKGROUND_FADE_TAG);
    spr->runAction(sequence);
}

bool restoreDefaultBackground(cocos2d::CCSprite* spr) {
    if (!spr)
        return false;

    auto snapshot = static_cast<BackgroundSnapshot*>(
        spr->getUserObject("default-background"_spr)
    );
    if (!snapshot)
        return false;

    runBackgroundFade(spr, [spr, snapshot]() {
        if (snapshot->frame)
            spr->setDisplayFrame(snapshot->frame);
        spr->setScaleX(snapshot->scaleX);
        spr->setScaleY(snapshot->scaleY);
        spr->setPosition(snapshot->position);
        // Restored backgrounds always show at full white, like applied ones.
        spr->setColor(ccc3(255, 255, 255));
    });
    return true;
}



// Placement is stored per image, keyed by the canonical relative path, e.g.
// {"Background/foo.png": 2}. The old single "image-placement" scalar is kept
// only as the default for images that have no entry yet, so existing installs
// keep their previous fit mode until each image is changed individually.
std::map<std::string, int64_t> getImagePlacements() {
    return Mod::get()->getSavedValue<std::map<std::string, int64_t>>("image-placements");
}

// Returns the default placement mode for images that have no entry in the
// "image-placements" map. The old single "image-placement" scalar is kept for
// backwards compatibility.
ImagePlacement getDefaultImagePlacement() {
    return static_cast<ImagePlacement>(
        Mod::get()->getSavedValue<int64_t>("image-placement", 0)
    );
}

// Looks up the fit mode of one image; falls back to the legacy default.
ImagePlacement getImagePlacementFor(std::string const& savedPath) {
    auto canonical = canonicalSavedPath(savedPath);
    auto placements = getImagePlacements();
    if (auto it = placements.find(canonical); it != placements.end())
        return static_cast<ImagePlacement>(it->second);
    return getDefaultImagePlacement();
}

ImagePlacement getImagePlacementForFile(asp::fs::Path const& file) {
    return getImagePlacementFor(pathToSaved(file));
}

void setImagePlacementFor(std::string const& savedPath, ImagePlacement placement) {
    auto canonical = canonicalSavedPath(savedPath);
    auto placements = getImagePlacements();
    placements[canonical] = static_cast<int64_t>(placement);
    Mod::get()->setSavedValue("image-placements", placements);
}

void setImagePlacementForFile(asp::fs::Path const& file, ImagePlacement placement) {
    setImagePlacementFor(pathToSaved(file), placement);
}

char const* imagePlacementName(ImagePlacement placement) {
    switch (placement) {
        case ImagePlacement::Fit: return "Fit";
        case ImagePlacement::Fill: return "Fill";
        default: return "Stretch";
    }
}

// Applies `path` to `spr` using that image's own placement mode.
// `animate == true`  : fade the old frame out, swap at the midpoint, fade in.
// `animate == false` : swap immediately (used when a covering background is created while invisible, then faded in by the caller, so the default material never flashes).
bool applyImageToSprite(
    CCSprite* spr,
    asp::fs::Path const& path,
    bool animate
) {
    if (!spr || path.empty() || !path.exists())
        return false;

    rememberDefaultBackground(spr);

    auto image = CCSprite::create(path.string().c_str());
    if (!image)
        return false;

    // A sprite that belongs to the interface itself (i.e. not a covering
    // background created by this mod) is tagged with the game's conventional
    // background ID once an image is applied to it, so the applied wallpaper
    // stays discoverable as "background". Mod-created coverings keep the
    // namespaced "background"_spr ID assigned by their callers.
    std::string ourID = "background"_spr;
    if (spr->getID() != ourID)
        spr->setID("background");

    // Keep the decoded sprite alive until the swap happens halfway through
    // the fade.
    geode::Ref<CCSprite> imageRef = image;
    auto placement = getImagePlacementForFile(path);

    auto applyNow = [spr, imageRef, placement]() {
        if (!imageRef)
            return;
        if (auto frame = imageRef->displayFrame())
            spr->setDisplayFrame(frame);

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        auto size = spr->getContentSize();
        if (size.width > 0.f && size.height > 0.f) {
            float scaleX = winSize.width / size.width;
            float scaleY = winSize.height / size.height;

            switch (placement) {
                case ImagePlacement::Fit: {
                    float scale = std::min(scaleX, scaleY);
                    scaleX = scaleY = scale;
                    break;
                }
                case ImagePlacement::Fill: {
                    float scale = std::max(scaleX, scaleY);
                    scaleX = scaleY = scale;
                    break;
                }
                default:
                    break; // Stretch: per-axis scale already computed
            }

            spr->setScaleX(scaleX);
            spr->setScaleY(scaleY);

            // Center the image on screen for every mode and anchor.
            auto anchor = spr->getAnchorPoint();
            spr->setPosition(ccp(
                winSize.width * 0.5f + (anchor.x - 0.5f) * size.width * scaleX,
                winSize.height * 0.5f + (anchor.y - 0.5f) * size.height * scaleY
            ));
        }
    };

    // A newly created covering background applies its first image instantly
    // while invisible; the caller fades it in afterwards. Fading the swap
    // here would briefly show the default material.
    if (!animate) {
        applyNow();
        return true;
    }

    runBackgroundFade(spr, applyNow);
    return true;
}

// `keyOverride` lets scoped call sites (per-level id, daily/weekly/event,
// gauntlet map, list name) use their real saved key instead of the layer's
// class name, which backgroundKeyFor would return for existing sprites.
bool tryReplace(
    CCSprite* spr,
    std::string subFolder,
    std::string fileName,
    std::string const& keyOverride
) {
    if (!spr)
        return false;

    const std::string key = keyOverride.empty()
        ? backgroundKeyFor(spr, fileName)
        : keyOverride;
    const std::string quality = textureQualitySuffix();

    // A path explicitly chosen in the picker always wins.
    if (auto savedPath = savedToPath(getSavedBackground(key)); !savedPath.empty()) {
        if (applyImageToSprite(spr, savedPath)) {
            setBackgroundTag(spr, key);
            return true;
        }
    }

    // Otherwise fall back to the legacy per-folder layout, then flat files in
    // the config root (e.g. config/MenuLayer.png).
    const std::vector<asp::fs::Path> candidates = {
        configDir() / subFolder / (fileName + quality + ".png"),
        configDir() / subFolder / (fileName + ".png"),
        configDir() / (fileName + quality + ".png"),
        configDir() / (fileName + ".png"),
        configDir() / (key + quality + ".png"),
        configDir() / (key + ".png"),
    };

    for (auto const& path : candidates) {
        if (!path.exists())
            continue;
        if (applyImageToSprite(spr, path)) {
            setBackgroundTag(spr, key);
            return true;
        }
    }

    return false;
}
