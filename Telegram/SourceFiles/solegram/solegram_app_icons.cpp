/*
This file is part of Solegram Desktop,
an unofficial desktop client based on Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/ykypa/solegram-desktop/blob/main/LEGAL
*/
#include "solegram/solegram_app_icons.h"

#include "core/application.h"
#include "solegram/solegram_settings.h"
#include "tray.h"
#include "window/main_window.h"
#include "window/window_controller.h"

#include <QtCore/QDate>
#include <QtGui/QPainter>
#include <QtGui/QPainterPath>
#include <QtSvg/QSvgRenderer>

namespace Solegram::AppIcons {
namespace {

constexpr auto kChosenKey = "app_icon";
constexpr auto kSeasonalKey = "app_icon_seasonal";

// Android adaptive icons are 108 x 108 with the visible part in the middle
// 72 x 72, launchers round it off: we cut it as a squircle of radius 20.
constexpr auto kViewport = 108.;
constexpr auto kVisible = 72.;
constexpr auto kRadius = 20.;

// Window::Logo() keeps a transparent margin of 7 px out of 256.
constexpr auto kLogoSize = 256;
constexpr auto kLogoMargin = 7;

struct State {
	int generation = 0;
	QString logoFor;
	QImage logo;
	QImage logoNoMargin;
	rpl::event_stream<> changes;
};

[[nodiscard]] State &GetState() {
	static auto result = State();
	return result;
}

[[nodiscard]] std::optional<QString> SeasonIcon(QDate date) {
	const auto month = date.month();
	const auto day = date.day();
	if ((month == 10 && day >= 25) || (month == 11 && day == 1)) {
		return u"halloween"_q;
	} else if ((month == 12 && day >= 20) || (month == 1 && day <= 10)) {
		return u"newyear"_q;
	}
	return std::nullopt;
}

void Changed() {
	auto &state = GetState();
	if (state.logoFor == CurrentId()) {
		return;
	}
	++state.generation;
	state.logoFor = QString();
	state.changes.fire({});
}

void EnsureLogo() {
	auto &state = GetState();
	const auto id = CurrentId();
	if (state.logoFor == id && !state.logo.isNull()) {
		return;
	}
	state.logoFor = id;
	state.logoNoMargin = Render(id, kLogoSize);
	state.logo = QImage(
		kLogoSize,
		kLogoSize,
		QImage::Format_ARGB32_Premultiplied);
	state.logo.fill(Qt::transparent);
	auto p = QPainter(&state.logo);
	p.setRenderHint(QPainter::SmoothPixmapTransform);
	const auto inner = kLogoSize - 2 * kLogoMargin;
	p.drawImage(
		QRect(kLogoMargin, kLogoMargin, inner, inner),
		Render(id, inner));
}

} // namespace

const std::vector<Icon> &List() {
	static const auto result = std::vector<Icon>{
		{ u"sunset"_q, Group::Colors, false, tr::lng_sg_icon_sunset },
		{ u"gold"_q, Group::Colors, false, tr::lng_sg_icon_gold },
		{ u"ocean"_q, Group::Colors, false, tr::lng_sg_icon_ocean },
		{ u"aurora"_q, Group::Colors, false, tr::lng_sg_icon_aurora },
		{ u"ember"_q, Group::Colors, false, tr::lng_sg_icon_ember },
		{ u"midnight"_q, Group::Colors, false, tr::lng_sg_icon_midnight },
		{ u"sakura"_q, Group::Colors, false, tr::lng_sg_icon_sakura },
		{ u"mint"_q, Group::Colors, false, tr::lng_sg_icon_mint },
		{ u"lavender"_q, Group::Colors, false, tr::lng_sg_icon_lavender },
		{ u"snow"_q, Group::Colors, false, tr::lng_sg_icon_snow },
		{ u"graphite"_q, Group::Colors, false, tr::lng_sg_icon_graphite },

		{ u"m3sky"_q, Group::Material, false, tr::lng_sg_icon_m3sky },
		{ u"m3sage"_q, Group::Material, false, tr::lng_sg_icon_m3sage },
		{ u"m3rose"_q, Group::Material, false, tr::lng_sg_icon_m3rose },
		{ u"m3apricot"_q, Group::Material, false, tr::lng_sg_icon_m3apricot },
		{ u"m3lilac"_q, Group::Material, false, tr::lng_sg_icon_m3lilac },
		{ u"m3teal"_q, Group::Material, false, tr::lng_sg_icon_m3teal },
		{ u"m3night"_q, Group::Material, false, tr::lng_sg_icon_m3night },
		{ u"m3paper"_q, Group::Material, false, tr::lng_sg_icon_m3paper },

		{ u"halloween"_q, Group::Themed, true, tr::lng_sg_icon_halloween },
		{ u"newyear"_q, Group::Themed, true, tr::lng_sg_icon_newyear },
		{ u"spring"_q, Group::Themed, true, tr::lng_sg_icon_spring },
		{ u"summer"_q, Group::Themed, true, tr::lng_sg_icon_summer },
		{ u"space"_q, Group::Themed, true, tr::lng_sg_icon_space },
		{ u"noir"_q, Group::Themed, true, tr::lng_sg_icon_noir },
		{ u"agency"_q, Group::Themed, true, tr::lng_sg_icon_agency },
		{ u"comic"_q, Group::Themed, true, tr::lng_sg_icon_comic },
		{ u"money"_q, Group::Themed, true, tr::lng_sg_icon_money },
		{ u"lab"_q, Group::Themed, true, tr::lng_sg_icon_lab },
		{ u"backrooms"_q, Group::Themed, true, tr::lng_sg_icon_backrooms },
		{ u"dalgona"_q, Group::Themed, true, tr::lng_sg_icon_dalgona },
		{ u"door"_q, Group::Themed, true, tr::lng_sg_icon_door },
		{ u"pixel"_q, Group::Themed, true, tr::lng_sg_icon_pixel },
		{ u"notebook"_q, Group::Themed, true, tr::lng_sg_icon_notebook },
		{ u"holo"_q, Group::Themed, true, tr::lng_sg_icon_holo },
		{ u"holo_light"_q, Group::Themed, true, tr::lng_sg_icon_holo_light },
	};
	return result;
}

const Icon *Find(const QString &id) {
	const auto &list = List();
	const auto i = ranges::find(list, id, &Icon::id);
	return (i != end(list)) ? &*i : nullptr;
}

QString ChosenId() {
	const auto id = Config().string(kChosenKey, kDefaultId);
	return Find(id) ? id : QString(kDefaultId);
}

void SetChosen(const QString &id) {
	if (!Find(id)) {
		return;
	}
	Config().set(kChosenKey, id);
	Changed();
}

bool SeasonalEnabled() {
	return Config().flag(kSeasonalKey, false);
}

void SetSeasonalEnabled(bool enabled) {
	Config().set(kSeasonalKey, enabled);
	Changed();
}

QString CurrentId() {
	if (SeasonalEnabled()) {
		if (const auto season = SeasonIcon(QDate::currentDate())) {
			return *season;
		}
	}
	return ChosenId();
}

QImage Render(const QString &id, int size) {
	const auto icon = Find(id);
	auto result = QImage(size, size, QImage::Format_ARGB32_Premultiplied);
	result.fill(Qt::transparent);
	if (!icon || size <= 0) {
		return result;
	}
	auto p = QPainter(&result);
	p.setRenderHint(QPainter::Antialiasing);
	p.setRenderHint(QPainter::SmoothPixmapTransform);
	const auto target = QRectF(0, 0, size, size);
	const auto skip = (kViewport - kVisible) / 2.;
	if (icon->layers) {
		for (const auto &layer : { u"bg"_q, u"fg"_q }) {
			const auto image = QImage(u":/solegram/app_icons/%1_%2.webp"_q
				.arg(id, layer));
			if (image.isNull()) {
				continue;
			}
			const auto scale = image.width() / kViewport;
			p.drawImage(
				target,
				image,
				QRectF(
					skip * scale,
					skip * scale,
					kVisible * scale,
					kVisible * scale));
		}
	} else {
		auto svg = QSvgRenderer(u":/solegram/app_icons/%1.svg"_q.arg(id));
		svg.setViewBox(QRectF(skip, skip, kVisible, kVisible));
		svg.render(&p, target);
	}

	// Cut the squircle out with an antialiased edge.
	auto mask = QPainterPath();
	const auto radius = size * kRadius / kVisible;
	mask.addRoundedRect(target, radius, radius);
	p.setCompositionMode(QPainter::CompositionMode_DestinationIn);
	p.fillPath(mask, Qt::white);
	p.end();
	return result;
}

const QImage &Logo() {
	EnsureLogo();
	return GetState().logo;
}

const QImage &LogoNoMargin() {
	EnsureLogo();
	return GetState().logoNoMargin;
}

int Generation() {
	return GetState().generation;
}

rpl::producer<> Changes() {
	return GetState().changes.events();
}

void ApplyEverywhere() {
	if (!Core::IsAppLaunched()) {
		return;
	}
	auto &app = Core::App();
	app.refreshApplicationIcon();
	app.enumerateWindows([](not_null<Window::Controller*> window) {
		window->widget()->updateWindowIcon();
	});
	app.tray().updateIconCounters();
}

} // namespace Solegram::AppIcons
