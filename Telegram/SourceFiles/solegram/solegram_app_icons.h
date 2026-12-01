/*
This file is part of Solegram Desktop,
an unofficial desktop client based on Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/ykypa/solegram-desktop/blob/main/LEGAL
*/
#pragma once

#include "lang/lang_keys.h"

namespace Solegram::AppIcons {

// The app icons of Solegram for Android, the same set and the same names.
enum class Group {
	Colors,
	Themed,
	Material,
};

struct Icon {
	QString id;
	Group group = Group::Colors;
	bool layers = false; // Raster background and foreground (themed icons).
	tr::phrase<> title;
};

[[nodiscard]] const std::vector<Icon> &List();
[[nodiscard]] const Icon *Find(const QString &id);

inline constexpr auto kDefaultId = "sunset";

// The icon the user picked.
[[nodiscard]] QString ChosenId();
void SetChosen(const QString &id);

// Halloween and New Year icons for their seasons, then the user's own.
[[nodiscard]] bool SeasonalEnabled();
void SetSeasonalEnabled(bool enabled);

// The icon shown now: the seasonal one in its season, else the chosen one.
[[nodiscard]] QString CurrentId();

// The icon as a rounded square ("squircle") of the given side, in pixels.
[[nodiscard]] QImage Render(const QString &id, int size);

// The current icon as Window::Logo() and Window::LogoNoMargin() need it.
[[nodiscard]] const QImage &Logo();
[[nodiscard]] const QImage &LogoNoMargin();

// Grows each time the shown icon changes (for caches of scaled icons).
[[nodiscard]] int Generation();
[[nodiscard]] rpl::producer<> Changes();

// Puts the current icon on the windows, the taskbar and the tray.
void ApplyEverywhere();

} // namespace Solegram::AppIcons
