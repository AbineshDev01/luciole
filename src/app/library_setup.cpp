#include "app/library_setup.h"

#include "config/keybinds.h"
#include "core/application_identity.h"
#include "core/files/resource_paths.h"
#include "core/ui_strings.h"
#include "i18n/i18n.h"
#include "imaging/pixbuf_image_decoder.h"
#include "luciole_build_info.h"
#include "ui/palette_file.h"
#include "ui/style.h"

#include <cstdlib>
#include <string_view>
namespace luciole {
  void initializeLibrary() {
    setApplicationIdentity({.name = "luciole", .envPrefix = "LUCIOLE"});
    const char* assetsOverride = std::getenv("LUCIOLE_ASSETS_DIR");
    const char* libraryOverride = std::getenv("LUCIOLE_LIBRARY_ASSETS_DIR");
    paths::setAssetRoots({
        .application = assetsOverride != nullptr ? assetsOverride : LUCIOLE_INSTALL_ASSETSDIR,
        .library = libraryOverride != nullptr ? libraryOverride : LUCIOLE_INSTALL_ASSETSDIR,
    });
    i18n::Service::instance().init();
    Style::setRtl(i18n::Service::instance().rtl());
    setUiStrings({
        .keyName = [](std::string_view name) { return keybindKeyNameLabel(name); },
        .selectPlaceholder = [] { return i18n::tr("app.library-setup.select-placeholder"); },
    });
    installPixbufImageDecoder();
    // PaletteWatcher applies colors.toml once the main loop owner exists.
    setPalette(defaultPalette(ColorScheme::Dark));
  }
} // namespace luciole
