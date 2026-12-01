/*
This file is part of Solegram Desktop,
an unofficial desktop client based on Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/ykypa/solegram-desktop/blob/main/LEGAL
*/
#pragma once

namespace Solegram::Lang {

// Solegram's own strings for a language, put over any language pack
// (the cloud packs of Telegram know nothing about Solegram).
// Key -> value, as in a .strings file. Empty for languages we don't have.
[[nodiscard]] const std::vector<std::pair<QByteArray, QByteArray>> &Overrides(
	const QString &languageId);

// The app's name where a language pack still says Telegram Desktop.
[[nodiscard]] QString Rebrand(QString value);

} // namespace Solegram::Lang
