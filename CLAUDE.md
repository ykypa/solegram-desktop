# Solegram Desktop — передача дел

Solegram Desktop — форк Telegram Desktop (tdesktop, C++/Qt 6, GPLv3) под бренд
Solegram. Это ПК-версия Android-клиента Solegram.

`AGENTS.md` — руководство самого tdesktop. Его разделы о коде (стиль, API, RPL,
UI-стили, локализация, сборка) действуют и здесь. Разделы «AI Tasks» (очередь
`ai-tdesktop`), правила коммитов (`[ai]`, запрет трейлеров, `Task:`) и
private-ci к Solegram **не относятся**, вместо них — правила ниже.

## Правила владельца (обязательны)

- Владелец пишет по-русски — отвечать по-русски.
- Никогда не печатать, не вставлять в чат и не коммитить секреты: api_id/api_hash,
  ключи подписи, пароли, файлы с настройками сборки. Не просить секреты в чате —
  владелец кладёт файлы сам и говорит, где они.
- Никогда не использовать официальные или тестовые ключи Telegram API
  (`TDESKTOP_API_TEST` не включать). У Solegram свой api_id/api_hash.
- Почту владельца никуда не вставлять.
- Скриншоты владельца (образцы дизайна) никогда не класть в репозиторий:
  они лежат в `C:\Users\pauch\solegram_desktop\reference\` (вне `tdesktop\`)
  и содержат личные данные.
- Коммиты: автор `SBLauncherRBLX <283187619+SBLauncherRBLX@users.noreply.github.com>`
  (задан в локальном git config этого клона), без названий моделей в тексте
  коммита (кроме трейлеров атрибуции, которые добавляет среда).
- Pull request'ы — только по просьбе. Агентов не запускать без просьбы.
- Личный ПК владельца: перед установкой программ, занятием большого места или
  изменениями вне папки проекта — сказать, что и зачем, и дождаться согласия.
- Никаких настоящих логотипов, чужих брендов и персонажей в иконках; название и
  логотип Telegram как бренд не использовать.
- Не рекламировать режим призрака, сохранение удалённых сообщений, скрытие
  спонсорских сообщений.

## Репозитории

- Этот: `ykypa/solegram-desktop` (публичный, GPLv3 — код открыт). Ветка `main`.
  Remotes: `origin` = ykypa/solegram-desktop, `upstream` = telegramdesktop/tdesktop.
- Android-исходники: приватный `ykypa/Soleprivate` — только для справки (бренд,
  логотип, цвета, строки). Ничего туда не коммитить и не пушить.
- Android-сборки: публичный `ykypa/Solegram`.
- Старые имена `SBLauncherRBLX/*` только перенаправляют — нигде не использовать.
- Подмодули (`Telegram/lib_*`, `Telegram/ThirdParty/*`, `cmake`) указывают на
  репозитории desktop-app/upstream. Правки по возможности делать в основном
  репозитории; если без правки подмодуля не обойтись — сначала обсудить с
  владельцем (понадобится свой форк подмодуля).

## Бренд

- Цвет: фон иконки `#FF5B3A`, логотип на нём `#FFF2EF` / `#FFCEC4`.
  Баннеры: градиент `#ff6a48 → #f2462c`, акцент `#ff8a66`.
- Логотип: полусолнце над двумя полосками-капсулами. viewBox `34.9 36.295 38.2 35.41`:
  дуга радиуса 18.6 с центром (54, 55.395), плоский низ на y 56.635; полоски
  38.345–69.655 × 59.115–63.765 и 45.165–62.835 × 66.555–71.205, скругление 2.325.

## Машина владельца (Windows)

- Windows 11 Pro for Workstations, i3-12100F (4 ядра/8 потоков), 16 ГБ ОЗУ,
  один SSD 500 ГБ (диск C:).
- Установлено: Git 2.55, GitHub CLI (вход под SBLauncherRBLX), Python 3.13.17
  с python.org (`%LOCALAPPDATA%\Programs\Python\Python313`, первым в PATH;
  Python из Store не использовать), Visual Studio Community 2026 (18.x) с C++,
  MSVC 14.44 (v144.4) + ATL, MSVC 14.52, Windows SDK 10.0.26100.0, CMake из VS.
- BuildPath: `C:\Users\pauch\solegram_desktop` — в нём `tdesktop\` (этот репозиторий),
  `Libraries\`, `ThirdParty\` (их создаёт и наполняет скрипт prepare).

## Сборка

Все команды — в терминале, инициализированном так (x64, набор 14.44 обязателен,
`VSLANG=1033` обязателен — Windows и VS на русском, а configure FFmpeg понимает
только английский вывод cl.exe; английский языковой пакет VS установлен):

    %comspec% /k "set VSLANG=1033 && "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" -vcvars_ver=14.44"

1. Зависимости (часы; повторный запуск пропускает готовое), из BuildPath:

       tdesktop\Telegram\build\prepare\win.bat silent

   `silent` — без вопросов (пересобирает устаревшие стадии сам).
   Debug-библиотеки собираются всегда, `skip-release` пропускает Release.
2. Конфигурация (api_id берётся из файла владельца сам, см. ниже), из `tdesktop\Telegram`:

       configure.bat x64

3. Сборка: `cmake --build out --config Release --target Telegram -- /m:1`
   (или Debug). CMake-цель по-прежнему называется `Telegram`, но exe на
   Windows — `Solegram.exe`. Результат — `out\Release\Solegram.exe` (~255 МБ).
   `/m:1` обязателен на этой машине (16 ГБ ОЗУ): без него параллельные проекты
   по 8 cl.exe с PCH по 0,5 ГБ съедают память (ошибка C1060). Полная сборка
   Release с нуля — около 1,5 ч.

Место: `Libraries\` ~49 ГБ, `out\` после Release ~20 ГБ. Отладочная информация
в Release выключена в корневом `CMakeLists.txt` (upstream встраивает /Z7 в
каждый .obj — это 50+ ГБ и переполнение диска).

Известные грабли:
- Пока идёт большой `git push`, канал забит и pacman (MSYS2) в prepare падает
  по тайм-аутам зеркал. Не запускать prepare параллельно с пушем.
- После такого падения папку `ThirdParty\msys64` может держать фоновый процесс —
  подождать и удалить её вручную, потом перезапустить prepare.
- Установщик VS (`setup.exe modify ... --passive`) нужно запускать с правами
  администратора и когда не висят фоновые `MSBuild.exe`/`vctip.exe` от сборки
  (иначе коды 5007 / 8006).
- Пуш всей истории одним запросом падает с HTTP 408 — пушить частями
  (`git push origin <коммит>:refs/heads/main` по ~3000 коммитов).

### Секреты (api_id/api_hash)

Файл кладёт владелец **вне репозитория**:
`C:\Users\pauch\solegram_desktop\secrets\solegram_api.cmake` (рядом с `tdesktop\`).
Формат — две строки CMake:

    set(TDESKTOP_API_ID <число>)
    set(TDESKTOP_API_HASH "<hash>")

`Telegram/cmake/telegram_options.cmake` подключает его сам (путь можно
переопределить переменной CMake или окружения `SOLEGRAM_API_FILE` — для CI),
поэтому configure запускается **без** `-D TDESKTOP_API_*`, и значения не попадают
в `CMakeCache.txt`. Файл никогда не читать вслух, не печатать, не коммитить.
Сгенерированные файлы сборки в `out/` содержат значения — `out/` в `.gitignore`,
не выкладывать. `TDESKTOP_API_TEST=ON` теперь ошибка сборки.

## План работ

1. Ребрендинг: название, иконки, цвета, «О программе», отключение чужого
   автообновления (update_checker), отключение тестовых ключей.
2. Свой api_id через файл владельца.
3. Первая успешная сборка на этом ПК.
4. Фишки (порядок предложен, владелец может поменять): свои цвета и метки
   профиля, совместимые с Android (метки в био U+2063/U+2064, карточка профиля
   в подписи баннерного поста личного канала) → обмен темами `.solegram`
   (JSON `"solegram-theme"` v1) → очистка ссылок от трекинга и метаданных
   файлов → эффекты ника → стеклянный интерфейс → Profile V2 (пузыри подарков
   вокруг аватарки) → плагины на Python (совместимые с exteraGram).
5. Сборки для других ОС — позже, в GitHub Actions.

## Карта кода (заполнять по ходу)

- `Telegram/SourceFiles/core/version.h` — версия (основа: tdesktop v7.4.7).
- `Telegram/cmake/telegram_options.cmake` — api_id/api_hash, `TDESKTOP_API_TEST`.
- `Telegram/build/prepare/prepare.py` — подготовка зависимостей.
- `CMakeLists.txt` (корень) — принудительно выключены автообновление и отчёты о сбоях.
- `Telegram/CMakeLists.txt` — имя exe (`output_name`, на Windows `Solegram`).
- `Telegram/Resources/winrc/Telegram.rc` — сведения о файле exe.
- `Telegram/Resources/art/` — иконки; перерисовываются скриптом
  `Telegram/build/solegram/make_icons.ps1` (System.Drawing, без доп. программ).
- `Telegram/Resources/langs/lang.strings` — английские строки по умолчанию.
  Другие языки приходят с серверов Telegram (облачные языковые пакеты) и там
  останется «Telegram Desktop» — нужна своя подмена строк (задача на будущее).
- `Telegram/SourceFiles/platform/win/windows_app_user_model_id.cpp`,
  `specific_win.cpp`, `wallet_protection_win.cpp` — имена ярлыков,
  AppUserModelID, хранилище учётных данных: все переименованы, чтобы не
  пересекаться с установленным настоящим Telegram.
- `Telegram/SourceFiles/core/application.cpp` (`RegisterUrlScheme`) — регистрация
  ссылок `tg://`, `ton://`, `tonsite://` под именем `solegram`.
- `Telegram/SourceFiles/boxes/about_box.cpp` — окно «О программе».

## Ребрендинг: что ещё осталось

- Анимация самолётика на экране входа (`Resources/icons/intro_plane_*`) и прочие
  картинки с логотипом Telegram.
- Цвета интерфейса (акцент `#FF5B3A` вместо синего) — `Resources/colors.palette`.
- Подмена строк с «Telegram Desktop» в облачных языковых пакетах (в т.ч. русском).
- Файлы Linux/macOS (desktop-файлы, plist, bundle id) — при переходе к CI.

## Что сделано

- 2026-11-29: проверена машина, установлены Python 3.13 и VS 2026 (C++, MSVC 14.44,
  SDK 26100). Склонирован tdesktop, ветка `main` от тега v7.4.7, запушена в
  ykypa/solegram-desktop. Заведён этот файл.
- 2026-11-29: ребрендинг, часть 1 — имя «Solegram Desktop», `Solegram.exe`, новый
  AppId `{CE559A8B-D2F1-48DE-996F-F3C4F21A4F71}`, данные в `%APPDATA%\Solegram Desktop`,
  свои имена ярлыков/AppUserModelID, иконки с полусолнцем, «О программе» со
  ссылками на наш репозиторий, api_id из файла владельца, запрет тестовых ключей,
  автообновление и отчёты о сбоях Telegram выключены. Запущена подготовка
  библиотек (prepare). Сборка ещё не проверялась.
- 2026-11-29: подготовка библиотек прошла (35/35), первая сборка Release
  успешна: `out\Release\Solegram.exe`, сведения о файле — Solegram Desktop.
  Запуск ещё не проверен: ждёт решения владельца про перехват `tg://`
  (на ПК стоит настоящий Telegram, он сейчас обработчик ссылок; Solegram при
  первом запуске перерегистрирует `tg://` на себя — `autoRegisterUrlScheme`
  в `core/application.cpp`).
- 2026-11-29: владелец разрешил перехват ссылок. Первый запуск успешен: окно
  открылось (D3D11, RTX 3070), `tg://` теперь открывает `Solegram.exe`.
  Неустановленная сборка хранит данные рядом с exe: `out\Release\tdata` —
  не удалять `out\` без предупреждения (там сеанс входа).
  Настоящий Telegram при своём запуске забирает `tg://` обратно.
