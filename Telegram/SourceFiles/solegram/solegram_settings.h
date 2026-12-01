/*
This file is part of Solegram Desktop,
an unofficial desktop client based on Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/ykypa/solegram-desktop/blob/main/LEGAL
*/
#pragma once

#include <QtCore/QJsonObject>
#include <QtCore/QJsonValue>

namespace Solegram {

// Solegram's own settings: one small JSON file next to the app data
// (tdata/solegram.json). It is kept apart from Telegram's settings so the
// same file can be backed up and moved between devices.
class Settings final {
public:
	[[nodiscard]] static Settings &Instance();

	[[nodiscard]] QString string(
		const QString &key,
		const QString &fallback = QString()) const;
	[[nodiscard]] bool flag(const QString &key, bool fallback) const;
	[[nodiscard]] int number(const QString &key, int fallback) const;
	[[nodiscard]] QJsonValue value(const QString &key) const;

	void set(const QString &key, const QJsonValue &value);
	void remove(const QString &key);

	// Fires the key that changed.
	[[nodiscard]] rpl::producer<QString> changes() const;
	[[nodiscard]] rpl::producer<> changes(const QString &key) const;

	[[nodiscard]] QJsonObject all() const;

private:
	Settings() = default;

	void ensureLoaded() const;
	void save() const;

	mutable QJsonObject _data;
	mutable bool _loaded = false;
	rpl::event_stream<QString> _changes;

};

[[nodiscard]] inline Settings &Config() {
	return Settings::Instance();
}

} // namespace Solegram
