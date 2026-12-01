/*
This file is part of Solegram Desktop,
an unofficial desktop client based on Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/ykypa/solegram-desktop/blob/main/LEGAL
*/
#include "settings/sections/settings_solegram.h"

#include "lang/lang_keys.h"
#include "settings/sections/settings_main.h"
#include "settings/settings_builder.h"
#include "settings/settings_common_session.h"
#include "solegram/solegram_app_icons.h"
#include "ui/painter.h"
#include "ui/rp_widget.h"
#include "ui/widgets/buttons.h"
#include "ui/wrap/vertical_layout.h"
#include "window/window_session_controller.h"
#include "styles/style_settings.h"
#include "styles/style_solegram.h"

#include <QtGui/QPainterPath>

namespace Settings {
namespace {

using namespace Builder;
namespace AppIcons = Solegram::AppIcons;

// The app icons of one group in rows, as the icon picker of Solegram for
// Android: the icon, its name under it, a ring round the chosen one.
class AppIconGrid final : public Ui::RpWidget {
public:
	AppIconGrid(QWidget *parent, AppIcons::Group group);

protected:
	int resizeGetHeight(int newWidth) override;
	void paintEvent(QPaintEvent *e) override;
	void mouseMoveEvent(QMouseEvent *e) override;
	void mousePressEvent(QMouseEvent *e) override;
	void mouseReleaseEvent(QMouseEvent *e) override;
	void leaveEventHook(QEvent *e) override;

private:
	struct Entry {
		const AppIcons::Icon *icon = nullptr;
		QString title;
		QImage image;
		QRect rect;
	};

	[[nodiscard]] int columns(int width) const;
	[[nodiscard]] int indexAt(QPoint point) const;
	void layout(int width);
	void setOver(int index);

	std::vector<Entry> _entries;
	int _over = -1;
	int _pressed = -1;

};

AppIconGrid::AppIconGrid(QWidget *parent, AppIcons::Group group)
: RpWidget(parent) {
	for (const auto &icon : AppIcons::List()) {
		if (icon.group == group) {
			_entries.push_back({ .icon = &icon });
		}
	}
	rpl::single(rpl::empty) | rpl::then(
		tr::lng_sg_icon_sunset() | rpl::to_empty
	) | rpl::on_next([=] {
		for (auto &entry : _entries) {
			entry.title = entry.icon->title(tr::now);
		}
		update();
	}, lifetime());

	AppIcons::Changes() | rpl::on_next([=] {
		update();
	}, lifetime());

	setMouseTracking(true);
}

int AppIconGrid::columns(int width) const {
	const auto available = width
		- st::sgAppIconGridPadding.left()
		- st::sgAppIconGridPadding.right();
	return std::max(available / st::sgAppIconCellWidth, 1);
}

void AppIconGrid::layout(int width) {
	const auto perRow = columns(width);
	const auto available = width
		- st::sgAppIconGridPadding.left()
		- st::sgAppIconGridPadding.right();
	const auto cell = available / perRow;
	for (auto i = 0, count = int(_entries.size()); i != count; ++i) {
		const auto row = i / perRow;
		const auto column = i % perRow;
		_entries[i].rect = QRect(
			st::sgAppIconGridPadding.left() + column * cell,
			st::sgAppIconGridPadding.top() + row * st::sgAppIconCellHeight,
			cell,
			st::sgAppIconCellHeight);
	}
}

int AppIconGrid::resizeGetHeight(int newWidth) {
	layout(newWidth);
	const auto perRow = columns(newWidth);
	const auto rows = (int(_entries.size()) + perRow - 1) / perRow;
	return st::sgAppIconGridPadding.top()
		+ rows * st::sgAppIconCellHeight
		+ st::sgAppIconGridPadding.bottom();
}

void AppIconGrid::paintEvent(QPaintEvent *e) {
	auto p = QPainter(this);
	PainterHighQualityEnabler hq(p);

	const auto size = st::sgAppIconSize;
	const auto ratio = style::DevicePixelRatio();
	const auto current = AppIcons::ChosenId();
	for (auto i = 0, count = int(_entries.size()); i != count; ++i) {
		auto &entry = _entries[i];
		if (!entry.rect.intersects(e->rect())) {
			continue;
		}
		if (entry.image.isNull()) {
			entry.image = AppIcons::Render(entry.icon->id, size * ratio);
			entry.image.setDevicePixelRatio(ratio);
		}
		const auto left = entry.rect.x() + (entry.rect.width() - size) / 2;
		const auto top = entry.rect.y() + st::sgAppIconRingSkip
			+ st::sgAppIconRing;
		const auto iconRect = QRect(left, top, size, size);
		const auto scale = (_pressed == i) ? 0.94 : 1.;
		if (scale != 1.) {
			p.save();
			p.translate(iconRect.center());
			p.scale(scale, scale);
			p.translate(-iconRect.center());
		}
		p.drawImage(iconRect, entry.image);
		if (scale != 1.) {
			p.restore();
		}

		const auto chosen = (entry.icon->id == current);
		if (chosen || _over == i) {
			const auto skip = st::sgAppIconRingSkip + st::sgAppIconRing / 2.;
			const auto ring = QRectF(iconRect).marginsAdded(
				{ skip, skip, skip, skip });
			const auto radius = ring.width() * 20. / 72.;
			auto pen = (chosen ? st::activeButtonBg : st::windowBgOver)->p;
			pen.setWidthF(st::sgAppIconRing);
			p.setPen(pen);
			p.setBrush(Qt::NoBrush);
			p.drawRoundedRect(ring, radius, radius);
		}

		p.setFont(st::sgAppIconLabelFont);
		p.setPen(chosen ? st::windowActiveTextFg : st::windowSubTextFg);
		const auto labelRect = QRect(
			entry.rect.x(),
			entry.rect.y() + st::sgAppIconLabelTop,
			entry.rect.width(),
			st::sgAppIconLabelFont->height);
		p.drawText(
			labelRect,
			st::sgAppIconLabelFont->elided(
				entry.title,
				entry.rect.width() - 4),
			style::al_top);
	}
}

int AppIconGrid::indexAt(QPoint point) const {
	for (auto i = 0, count = int(_entries.size()); i != count; ++i) {
		if (_entries[i].rect.contains(point)) {
			return i;
		}
	}
	return -1;
}

void AppIconGrid::setOver(int index) {
	if (_over == index) {
		return;
	}
	_over = index;
	setCursor((_over >= 0) ? style::cur_pointer : style::cur_default);
	update();
}

void AppIconGrid::mouseMoveEvent(QMouseEvent *e) {
	setOver(indexAt(e->pos()));
}

void AppIconGrid::mousePressEvent(QMouseEvent *e) {
	if (e->button() != Qt::LeftButton) {
		return;
	}
	_pressed = indexAt(e->pos());
	update();
}

void AppIconGrid::mouseReleaseEvent(QMouseEvent *e) {
	const auto pressed = std::exchange(_pressed, -1);
	update();
	if (pressed >= 0 && pressed == indexAt(e->pos())) {
		AppIcons::SetChosen(_entries[pressed].icon->id);
		AppIcons::ApplyEverywhere();
	}
}

void AppIconGrid::leaveEventHook(QEvent *e) {
	setOver(-1);
}

void AddAppIconGroup(
		SectionBuilder &builder,
		AppIcons::Group group,
		rpl::producer<QString> title,
		const QString &id) {
	builder.addSubsectionTitle({
		.id = id,
		.title = std::move(title),
		.keywords = { u"icon"_q, u"logo"_q, u"app"_q },
	});
	builder.add([=](const WidgetContext &ctx) {
		return SectionBuilder::WidgetToAdd{
			.widget = object_ptr<AppIconGrid>(ctx.container, group),
		};
	});
}

void BuildAppIconSection(SectionBuilder &builder) {
	builder.addSkip();
	AddAppIconGroup(
		builder,
		AppIcons::Group::Colors,
		tr::lng_sg_app_icon_colors(),
		u"solegram/app_icon"_q);
	AddAppIconGroup(
		builder,
		AppIcons::Group::Material,
		tr::lng_sg_app_icon_material(),
		u"solegram/app_icon_material"_q);
	AddAppIconGroup(
		builder,
		AppIcons::Group::Themed,
		tr::lng_sg_app_icon_themed(),
		u"solegram/app_icon_themed"_q);
	builder.addSkip();

	const auto seasonal = builder.addButton({
		.id = u"solegram/app_icon_seasonal"_q,
		.title = tr::lng_sg_app_icon_seasonal(),
		.st = &st::settingsButtonNoIcon,
		.toggled = rpl::single(AppIcons::SeasonalEnabled()),
		.keywords = { u"halloween"_q, u"new year"_q, u"season"_q },
	});
	if (seasonal) {
		seasonal->toggledChanges(
		) | rpl::filter([](bool value) {
			return (value != AppIcons::SeasonalEnabled());
		}) | rpl::on_next([](bool value) {
			AppIcons::SetSeasonalEnabled(value);
			AppIcons::ApplyEverywhere();
		}, seasonal->lifetime());
	}
	builder.addSkip();
	builder.addDividerText(tr::lng_sg_app_icon_seasonal_about());
}

void BuildSolegramSectionContent(SectionBuilder &builder) {
	builder.addSkip();
	builder.addSubsectionTitle({
		.id = u"solegram/app_icon_title"_q,
		.title = tr::lng_sg_app_icon(),
		.keywords = { u"icon"_q, u"logo"_q },
	});
	builder.addDividerText(tr::lng_sg_app_icon_about());
	BuildAppIconSection(builder);
}

class Solegram : public Section<Solegram> {
public:
	Solegram(
		QWidget *parent,
		not_null<Window::SessionController*> controller);

	[[nodiscard]] rpl::producer<QString> title() override;

private:
	void setupContent();

};

Solegram::Solegram(
	QWidget *parent,
	not_null<Window::SessionController*> controller)
: Section(parent, controller) {
	setupContent();
}

rpl::producer<QString> Solegram::title() {
	return tr::lng_sg_settings();
}

void Solegram::setupContent() {
	const auto content = Ui::CreateChild<Ui::VerticalLayout>(this);
	const SectionBuildMethod buildMethod = [](
			not_null<Ui::VerticalLayout*> container,
			not_null<Window::SessionController*> controller,
			Fn<void(Type)> showOther,
			rpl::producer<> showFinished) {
		auto builder = SectionBuilder(WidgetContext{
			.container = container,
			.controller = controller,
			.showOther = std::move(showOther),
			.isPaused = Window::PausedIn(
				controller,
				Window::GifPauseReason::Layer),
		});
		BuildSolegramSectionContent(builder);
	};
	build(content, buildMethod);
	Ui::ResizeFitChild(this, content);
}

const auto kMeta = BuildHelper({
	.id = Solegram::Id(),
	.parentId = MainId(),
	.title = &tr::lng_sg_settings,
	.icon = &st::menuIconSolegram,
}, [](SectionBuilder &builder) {
	BuildSolegramSectionContent(builder);
});

} // namespace

Type SolegramId() {
	return Solegram::Id();
}

} // namespace Settings
