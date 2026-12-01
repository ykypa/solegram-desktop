/*
This file is part of Solegram Desktop,
an unofficial desktop client based on Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/ykypa/solegram-desktop/blob/main/LEGAL
*/
#include "solegram/solegram_settings.h"

#include "settings.h"

#include <QtCore/QFile>
#include <QtCore/QJsonDocument>
#include <QtCore/QSaveFile>

namespace Solegram {
namespace {

[[nodiscard]] QString FilePath() {
	return cWorkingDir() + u"tdata/solegram.json"_q;
}

} // namespace

Settings &Settings::Instance() {
	static auto result = Settings();
	return result;
}

void Settings::ensureLoaded() const {
	if (_loaded) {
		return;
	}
	_loaded = true;
	auto file = QFile(FilePath());
	if (!file.open(QIODevice::ReadOnly)) {
		return;
	}
	auto error = QJsonParseError();
	const auto document = QJsonDocument::fromJson(file.readAll(), &error);
	if (error.error != QJsonParseError::NoError || !document.isObject()) {
		LOG(("Solegram Error: could not parse solegram.json: %1"
			).arg(error.errorString()));
		return;
	}
	_data = document.object();
}

void Settings::save() const {
	auto file = QSaveFile(FilePath());
	if (!file.open(QIODevice::WriteOnly)) {
		LOG(("Solegram Error: could not write solegram.json."));
		return;
	}
	file.write(QJsonDocument(_data).toJson(QJsonDocument::Indented));
	if (!file.commit()) {
		LOG(("Solegram Error: could not commit solegram.json."));
	}
}

QJsonValue Settings::value(const QString &key) const {
	ensureLoaded();
	return _data.value(key);
}

QString Settings::string(const QString &key, const QString &fallback) const {
	const auto v = value(key);
	return v.isString() ? v.toString() : fallback;
}

bool Settings::flag(const QString &key, bool fallback) const {
	const auto v = value(key);
	return v.isBool() ? v.toBool() : fallback;
}

int Settings::number(const QString &key, int fallback) const {
	const auto v = value(key);
	return v.isDouble() ? v.toInt(fallback) : fallback;
}

void Settings::set(const QString &key, const QJsonValue &value) {
	ensureLoaded();
	if (_data.value(key) == value) {
		return;
	}
	_data.insert(key, value);
	save();
	_changes.fire_copy(key);
}

void Settings::remove(const QString &key) {
	ensureLoaded();
	if (!_data.contains(key)) {
		return;
	}
	_data.remove(key);
	save();
	_changes.fire_copy(key);
}

rpl::producer<QString> Settings::changes() const {
	return _changes.events();
}

rpl::producer<> Settings::changes(const QString &key) const {
	return _changes.events(
	) | rpl::filter(rpl::mappers::_1 == key) | rpl::to_empty;
}

QJsonObject Settings::all() const {
	ensureLoaded();
	return _data;
}

} // namespace Solegram
