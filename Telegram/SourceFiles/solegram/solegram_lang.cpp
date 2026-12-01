/*
This file is part of Solegram Desktop,
an unofficial desktop client based on Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/ykypa/solegram-desktop/blob/main/LEGAL
*/
#include "solegram/solegram_lang.h"

#include "lang/lang_file_parser.h"

#include <QtCore/QFile>

namespace Solegram::Lang {
namespace {

using Pairs = std::vector<std::pair<QByteArray, QByteArray>>;

[[nodiscard]] Pairs Load(const QString &code) {
	auto result = Pairs();
	auto file = QFile(u":/solegram/langs/%1.strings"_q.arg(code));
	if (!file.open(QIODevice::ReadOnly)) {
		return result;
	}
	const auto parser = ::Lang::FileParser(file.readAll(), [&](
			QLatin1String key,
			const QByteArray &value) {
		result.emplace_back(QByteArray(key.data(), key.size()), value);
	});
	if (!parser.errors().isEmpty()) {
		LOG(("Solegram Lang Error: %1").arg(parser.errors()));
	}
	return result;
}

} // namespace

const Pairs &Overrides(const QString &languageId) {
	static const auto empty = Pairs();
	static const auto ru = Load(u"ru"_q);
	const auto id = languageId.toLower();
	if (id == u"ru"_q || id.startsWith(u"ru-"_q) || id.startsWith(u"ru_"_q)) {
		return ru;
	}
	return empty;
}

QString Rebrand(QString value) {
	return value.replace(u"Telegram Desktop"_q, u"Solegram Desktop"_q);
}

} // namespace Solegram::Lang
