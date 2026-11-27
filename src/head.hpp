#pragma once
#include <Geode/Geode.hpp>
#include <Geode/loader/Dispatch.hpp>

#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <string>
#include <string_view>
#include <vector>

using namespace geode::prelude;

// ---------------------------------------------------------------------------
// shared helpers
// ---------------------------------------------------------------------------
// This header holds the declarations the other translation units share:
//  - saved.json access (paths, background keys, display names, favorites,
//    per-image placement)
//  - applying an image to a background sprite with the fade transition
//  - the main menu's animated background cover/reveal helpers
//  - declarations for the picker windows implemented in ui.cpp
// The implementations live in helpers.cpp and the picker windows in ui.cpp.
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// process-wide state
// ---------------------------------------------------------------------------

asp::fs::Path const& configDir();

// Whether the picker is currently open.
extern bool already_has_menu;

// Names of the gauntlet maps, indexed by GauntletType - 1.
extern std::vector<std::string> const gauntletIndex;

// ---------------------------------------------------------------------------
// saved.json helpers
// ---------------------------------------------------------------------------

std::string normalizePathString(std::string path);

// Stored relative to the config folder without a root marker.
std::string pathToSaved(asp::fs::Path const& path);

std::string canonicalSavedPath(std::string const& saved);
asp::fs::Path savedToPath(std::string const& saved);
std::string pathForDisplay(std::string const& saved);
std::string displayPathWithoutRoot(std::string const& saved);

// Background names are limited to `maxLength` characters; the beginning is
// kept and the tail is cut.
std::string truncateName(std::string name, size_t maxLength = 30);

// Texture names are shown without their .png suffix in the picker.
std::string displayFileName(std::string const& fileName);

// ---------------------------------------------------------------------------
// dedicated background keys for levels / lists / gauntlet maps
// ---------------------------------------------------------------------------
// Editor levels and lists have no IDs in the base game, so "cvolton.level-id-api"
// optionally provides stable ones. It exports its API through Geode events, so
// no build-time dependency is required: the first call looks the exported
// function pointer up in the global event center and caches it. If the API mod
// is not installed (or the lookup fails), 0 is returned and the callers below
// fall back to a prefixed name key.
//
// `autoAssign` asks the API to create an ID for a level/list that does not have
// one yet; pass false when only looking up existing data (e.g. during deletion).
int getEditorLevelID(GJGameLevel* level, bool autoAssign);
int getEditorListID(GJLevelList* list, bool autoAssign);

// An editor level is either flagged editable or registered in LocalLevelManager.
// Online / saved levels are not in that manager, so they keep using their
// online level ID instead of an editor ID.
bool isEditorLevel(GJGameLevel* level);

// Saved background key of a level:
//   online / saved level -> "le-<onlineID>"
//   editor level         -> "le-<editorID>" (or "le-n:<name>" without the API)
// The prefix keeps level, list and gauntlet keys apart in the flat saved map.
std::string levelBackgroundKey(GJGameLevel* level, bool autoAssign = true);

// Saved background key of a list: "li-<listID>" for online lists and
// "li-<editorID>" for editable lists. Same fallback rules as levels.
std::string listBackgroundKey(GJLevelList* list, bool autoAssign = true);

// Gauntlet map keys are stored as "g-<lowercase map name>", e.g. "g-fire".
std::string gauntletBackgroundKey(std::string mapName);

// The "backgrounds" map is the heart of saved.json: it maps an interface key
// to the relative path of the image that interface should show. Keys are
// layer names ("LevelInfoLayer"), category names ("daily", "gauntlet"),
// per-level/list IDs ("le-123", "li-45") or gauntlet map keys ("g-fire").
std::map<std::string, std::string> getSavedBackgrounds();

// Saved image for one key; an empty string means "default background".
std::string getSavedBackground(std::string_view key);

// Records the image for one key. Callers still have to saveData().
void setSavedBackground(std::string_view key, std::string const& path);

// Erases the entry entirely instead of leaving an empty value behind.
void removeSavedBackground(std::string_view key);

// How many interfaces currently use `savedPath` as their background. Used by
// the replacement popup to decide whether a missing image's entry is now
// unused and can be removed.
int countSavedBackgroundUsage(std::string const& savedPath);

// Hands every saved background that points at `fromSaved` over to `toSaved`.
// Returns the number of interface entries that were rewritten; the caller is
// responsible for saveData() so a batch of changes lands in one write.
int replaceSavedBackgroundUsage(
    std::string const& fromSaved,
    std::string const& toSaved
);

// User-assigned display names. The mapping is stored in saved.json only; the
// file on disk is never renamed. Keys are canonicalized so older saves that
// still contain a "~/" prefix keep resolving.
std::map<std::string, std::string> getDisplayNames();
std::string getDisplayName(std::string const& savedPath);
void setDisplayName(std::string const& savedPath, std::string const& name);

// Favorites are canonicalized on read for the same backwards-compatibility
// reason as display names.
std::vector<std::string> getFavorites();

// Favorites are a plain list of canonical image paths; the picker's heart
// filter only shows entries from this list.
bool isFavorite(std::string const& savedPath);

// Adds or removes the image from the favorites list.
void setFavorite(std::string const& savedPath, bool favorite);

// Flips the favorite state and returns the new value.
bool toggleFavorite(std::string const& savedPath);

// ---------------------------------------------------------------------------
// background helpers
// ---------------------------------------------------------------------------

std::string textureQualitySuffix();
bool isImagePath(asp::fs::Path const& path);

// Remembers which interface filename / class a background sprite belongs to,
// so the picker can save the choice under the same key the hooks look up.
std::string backgroundTag(CCSprite* spr);
void setBackgroundTag(CCSprite* spr, std::string const& key);
std::string backgroundKeyFor(CCSprite* spr, std::string const& fallback);

// Remembers how a background sprite looked before this mod replaced its frame,
// so the picker can switch back to the default when the applied one is toggled
// off.
class BackgroundSnapshot final : public cocos2d::CCObject {
public:
    Ref<cocos2d::CCSpriteFrame> frame;
    float scaleX = 1.f;
    float scaleY = 1.f;
    cocos2d::CCPoint position;
    cocos2d::ccColor3B color = ccWHITE;

    static BackgroundSnapshot* capture(cocos2d::CCSprite* spr);
};

void rememberDefaultBackground(cocos2d::CCSprite* spr);

// ---------------------------------------------------------------------------
// main menu animated background
// ---------------------------------------------------------------------------

// MenuGameLayer draws the animated main-menu background and also handles taps
// on it (making the icon jump). Simply hiding it is not enough: the main menu
// can end up with visible but unresponsive buttons. Keep the layer alive
// underneath our covering background and cut its touch input instead; the
// original z-order is remembered for revealMenuGameLayer.
void coverMenuGameLayer(cocos2d::CCNode* layer);

// Undoes coverMenuGameLayer once our covering background is removed: the
// animated background gets its original z-order and touch input back.
void revealMenuGameLayer(cocos2d::CCNode* layer);

// Background switches fade out, swap, then fade back in. Both halves take
// 0.2 seconds.
inline constexpr float BACKGROUND_FADE_TIME = 0.2f;
inline constexpr int BACKGROUND_FADE_TAG = 0x4247;

// Runs `apply` on the sprite halfway through a fade-out / fade-in pair. The
// final opacity is remembered on the sprite so two quick switches do not end
// with an invisible background.
void runBackgroundFade(cocos2d::CCSprite* spr, std::function<void()> apply);

bool restoreDefaultBackground(cocos2d::CCSprite* spr);

// How an applied image is mapped onto the screen.
enum class ImagePlacement : int64_t {
    Stretch = 0, // stretch both axes independently to fill
    Fit = 1,     // long edge fits the window, short edge letterboxed
    Fill = 2,    // short edge fills the window, long edge overflows
};

// Placement is stored per image, keyed by the canonical relative path, e.g.
// {"Background/foo.png": 2}. The old single "image-placement" scalar is kept
// only as the default for images that have no entry yet, so existing installs
// keep their previous fit mode until each image is changed individually.
std::map<std::string, int64_t> getImagePlacements();
ImagePlacement getDefaultImagePlacement();

// Looks up the fit mode of one image; falls back to the legacy default.
ImagePlacement getImagePlacementFor(std::string const& savedPath);
ImagePlacement getImagePlacementForFile(asp::fs::Path const& file);
void setImagePlacementFor(std::string const& savedPath, ImagePlacement placement);
void setImagePlacementForFile(asp::fs::Path const& file, ImagePlacement placement);
char const* imagePlacementName(ImagePlacement placement);

// Applies `path` to `spr` using that image's own placement mode.
// `animate == true`  : fade the old frame out, swap at the midpoint, fade in.
// `animate == false` : swap immediately (used when a covering background is
//                      created while invisible, then faded in by the caller,
//                      so the default material never flashes).
bool applyImageToSprite(
    CCSprite* spr,
    asp::fs::Path const& path,
    bool animate = true
);

// `keyOverride` lets scoped call sites (per-level id, daily/weekly/event,
// gauntlet map, list name) use their real saved key instead of the layer's
// class name, which backgroundKeyFor would return for existing sprites.
bool tryReplace(
    CCSprite* spr,
    std::string subFolder,
    std::string fileName,
    std::string const& keyOverride = std::string()
);

// ---------------------------------------------------------------------------
// in-game background picker
// ---------------------------------------------------------------------------

// Returns whether the shortcut should open the picker on the current screen.
bool canOpenBackgroundPopup();
// Returns whether the game is currently showing its loading screen.
bool isLoadingScreen();

class BackgroundPopup;

class BackgroundPreviewPopup : public Popup {
protected:
    asp::fs::Path m_file;
    BackgroundPopup* m_owner = nullptr;
    cocos2d::CCSprite* m_applyIcon = nullptr;
    geode::LazySprite* m_image = nullptr;
    cocos2d::CCClippingNode* m_imageClip = nullptr;
    cocos2d::CCNode* m_imageFrame = nullptr;
    cocos2d::CCSize m_frameSize;
    cocos2d::CCMenu* m_buttonMenu = nullptr;
    cocos2d::CCMenu* m_renameMenu = nullptr;
    geode::TextInput* m_renameInput = nullptr;
    geode::Label* m_renameLabel = nullptr;
    geode::NineSlice* m_renameBg = nullptr;

    bool init(asp::fs::Path const& file, BackgroundPopup* owner);
    void loadImage();
    void updateImageLayout();
    bool isApplied() const;
    void enterRenameMode();
    void exitRenameMode();
    void updateRenameButtons();
    void onRename(cocos2d::CCObject* sender);
    void onRenameConfirm(cocos2d::CCObject* sender);
    void onExpand(cocos2d::CCObject* sender);
    void onCyclePlacement(cocos2d::CCObject* sender);
    void onApply(cocos2d::CCObject* sender);
    void onDelete(cocos2d::CCObject* sender);
    void onRefresh(cocos2d::CCObject* sender);
    void onHandover(cocos2d::CCObject* sender);

public:
    static BackgroundPreviewPopup* create(asp::fs::Path const& file, BackgroundPopup* owner);

    // Syncs the apply button's icon with the saved state. Public because the
    // replacement popup refreshes this window after rewriting saved entries.
    void updateApplyIcon();
};

// One editable background scope on screens that support more than the plain
// interface background (LevelInfoLayer, GauntletLayer, LevelListLayer, ...).
struct BackgroundScope {
    std::string label; // text shown on the scope toggle
    std::string key;   // key used in saved.json
    int tier = 0;      // 0 = Layer, 1 = Daily/Weekly/Event/Gauntlet, 2 = specific
};

class BackgroundPopup : public Popup {
protected:
    cocos2d::CCNode* m_targetLayer = nullptr;
    cocos2d::CCSprite* m_bgSprite = nullptr;
    cocos2d::CCSprite* m_currentThumb = nullptr;
    geode::Label* m_currentNameLabel = nullptr;
    geode::Label* m_scopeDescription = nullptr;
    geode::Label* m_currentPathLabel = nullptr;
    geode::TextInput* m_filterInput = nullptr;
    cocos2d::CCNode* m_filterToggle = nullptr;
    cocos2d::CCNode* m_favoriteToggle = nullptr;
    geode::Label* m_scopeLabel = nullptr;
    geode::NineSlice* m_scopeBg = nullptr;
    std::vector<BackgroundScope> m_scopes;
    size_t m_scopeIndex = 0;
    geode::ScrollLayer* m_list = nullptr;
    geode::Label* m_emptyLabel = nullptr;
    cocos2d::CCNode* m_spinner = nullptr;

    std::string m_layerKey;     // key used in saved.json
    std::string m_layerDisplay; // name shown in the header
    std::vector<asp::fs::Path> m_files;        // every scanned image
    std::vector<asp::fs::Path> m_visibleFiles; // files currently in the list
    std::string m_filterText;
    bool m_pathLabelGold = false;
    bool m_loadingSettings = false;
    bool m_scanning = false;
    bool m_favoritesOnly = false;
    bool m_filterEnabled = false;

    bool init() override;
    void startScan();
    void onScanFinished(std::vector<asp::fs::Path> files);
    void rebuildList(bool preserveScroll = false);
    cocos2d::CCNode* createCell(asp::fs::Path const& file, int index);
    void updateCurrentPreview();
    void updateScopeUi();
    asp::fs::Path fileForSender(cocos2d::CCObject* sender);
    void askEnableExtraLayer(asp::fs::Path const& file, char const* setting);
    void askDisableExtraLayer(char const* setting);

public:
    static BackgroundPopup* create();

    void rescan();
    void forgetFile(asp::fs::Path const& file);
    void applyFile(asp::fs::Path const& file);
    void refreshFile(asp::fs::Path const& file);

    void onClose(cocos2d::CCObject* sender) override;
    void onPreview(cocos2d::CCObject* sender);
    void onApply(cocos2d::CCObject* sender);
    void onDelete(cocos2d::CCObject* sender);
    void onRefresh(cocos2d::CCObject* sender);
    void onFavorite(cocos2d::CCObject* sender);
    void onToggleFavorites(cocos2d::CCObject* sender);
    void onCycleScope(cocos2d::CCObject* sender);
    void onToggleFilter(cocos2d::CCObject* sender);
    void onFilterChanged(std::string const& text);
    void onRescan(cocos2d::CCObject* sender);
    void onOpenConfigFolder(cocos2d::CCObject* sender);
    void clearBackground();

    // Saved path of the image that is currently in effect for the edited
    // scope, or "" when the default material applies. Used by the replacement
    // popup to know whether the current screen is affected.
    std::string effectiveSavedPath();
    // Re-resolves the effective image and re-applies it to the live sprite.
    // Called after a replacement changed the saved entries.
    void reapplyEffectiveBackground();

    friend class BackgroundPreviewPopup;
};

// Popup used by the preview window's replacement button: it lists every image
// the mod knows about (from display-names, including files that no longer
// exist) and lets the user pick one to replace with the image currently open in
// the preview. Confirming rewrites every saved interface background that used
// the picked image, so those screens show the previewed image instead.
class BackgroundSwapPopup : public Popup {
protected:
    asp::fs::Path m_source;                    // image that stays / replaces
    std::vector<asp::fs::Path> m_targets;      // images that can be replaced
    std::map<std::string, std::string> m_names; // canonical path -> display name
    BackgroundPopup* m_owner = nullptr;        // picker to refresh
    BackgroundPreviewPopup* m_preview = nullptr; // window showing the source
    geode::ScrollLayer* m_list = nullptr;

    bool init(
        asp::fs::Path const& source,
        BackgroundPopup* owner,
        BackgroundPreviewPopup* preview
    );
    void collectTargets();
    cocos2d::CCNode* createRow(asp::fs::Path const& file, int index);
    void onReplace(cocos2d::CCObject* sender);

public:
    static BackgroundSwapPopup* create(
        asp::fs::Path const& source,
        BackgroundPopup* owner,
        BackgroundPreviewPopup* preview
    );
};
