#include <Geode/Geode.hpp>

using namespace geode::prelude;

$on_mod(Loaded) {
    if (!Mod::get()->getSavedValue("migrated", false)) {
        auto path = geode::dirs::getModsSaveDir() / "alphalaneous.fine_outline" / "saved.json";
        if (auto res = file::readJson(path)) {
            auto data = res.unwrap();
            auto& container = Mod::get()->getSaveContainer();
            log::info("Migrating saved values from Fine Outline");
            const auto keys = { "p1-color", "p2-color", "override-color", "override-color-p1", "override-color-p2" };
            for (const auto& key : keys) {
                if (data.contains(key)) {
                    container[key] = data[key];
                }
            }
        }

        Mod::get()->setSavedValue("migrated", true);
    }
}