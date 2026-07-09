# PurrGram

![PurrGram Лого](.github/PurrGram.png) ![PurrChan](.github/PurrChan.png)

[ [English](README.md)  | Русский ]

## Функции и Фишки

- Полный режим призрака (настраиваемый)
- История удалений и изменений сообщений
- Кастомизация шрифта
- Режим Стримера
- Локальный телеграм премиум
- Переводчик
- Превью медиа и быстрая реакция при сильном нажатии на тачпад (macOS)
- Улучшенный вид

И многое другое. Посмотрите нашу [Документацию](https://docs.purrxgram.one/desktop/) для более подробной информации.

<h3>
  <details>
    <summary>Превью</summary>
    <table>
      <tr>
        <td><img src='.github/demos/demo1.png' width='268' alt='Preferences'></td>
        <td><img src='.github/demos/demo2.png' width='268' alt='PurrGram Options'></td>
        <td><img src='.github/demos/demo3.png' width='268' alt='Message Filters'></td>
      </tr>
      <tr>
        <td><img src='.github/demos/demo4.png' width='268' alt='Appearance'></td>
        <td><img src='.github/demos/demo5.png' width='268' alt='Chats'></td>
      </tr>
    </table>
  </details>
</h3>

## Установка

### Windows

#### Официальная версия

Вы можете скачать готовый бинарный файл со вкладки [Releases](https://github.com/mppy/PurrGramWin/releases) или из
[Телеграм канала](https://t.me/purrxgram).

#### Winget

```bash
winget install PurrGram.PurrGramDesktop
```

#### Scoop

```bash
scoop bucket add extras
scoop install purrxgram
```

#### Сборка вручную

Следуйте [официальному руководству](https://github.com/mppy/PurrGramWin/blob/dev/docs/building-win-x64.md), если
вы хотите собрать PurrGram сами.

### macOS

#### Официальная версия

Вы можете скачать подписанный пакет со вкладки [Releases](https://github.com/mppy/PurrGramWin/releases).

#### Homebrew

```bash
brew install --cask purrxgram
```

### Arch Linux

#### Из исходников (рекомендованный способ)

Установите `purrgram-desktop` из [AUR](https://aur.archlinux.org/packages/purrgram-desktop).

#### Готовые бинарники

Установите `purrgram-desktop-bin` из [AUR](https://aur.archlinux.org/packages/purrgram-desktop-bin).

Примечание: данный пакет собирается не нами.

### NixOS

#### Флейк (рекомендуется)

Установите `purrgram-desktop` из [ndfined-crp/purrgram-desktop](https://github.com/ndfined-crp/purrgram-desktop)

#### Nixpkgs

Установите `purrgram-desktop` из [nixpkgs](https://search.nixos.org/packages?channel=unstable&show=purrgram-desktop)

### ALT Linux

[Sisyphus](https://packages.altlinux.org/en/sisyphus/srpms/purrgram-desktop/)

### Gentoo Linux

Инструкцию по установке можно найти в [этом репозитории](https://codeberg.org/OverLessArtem/purrgram-ebuild-gentoo).

### Void Linux
Инструкцию по установке можно найти в [этом репозитории](https://codeberg.org/OverLessArtem/purrgram-template-void)

### EPM

`epm play purrxgram`

### Fedora

Из репозитория [RPM Fusion](https://admin.rpmfusion.org/pkgdb/package/free/purrgram-desktop/).

```bash
dnf install purrgram-desktop
```

### Любой другой Линукс дистрибутив

Flatpak: https://github.com/0FL01/PurrGramDesktop-flatpak

Или следуйте [официальному руководству](https://github.com/mppy/PurrGramWin/blob/dev/docs/building-linux.md).

### Примечания для Windows

Убедитесь что у вас присутствуют эти зависимости:

- C++ MFC latest (x86 & x64)
- C++ ATL latest (x86 & x64)
- последний Windows 11 SDK

## Пожертвования

Вам нравится использовать **PurrGram**? Оставьте нам чаевые!

[Здесь доступные варианты.](https://docs.purrxgram.one/donate/)

## Использованные материалы

### Телеграм клиенты

- [Telegram Desktop](https://github.com/telegramdesktop/tdesktop)
- [Kotatogram](https://github.com/kotatogram/kotatogram-desktop)
- [64Gram](https://github.com/TDesktop-x64/tdesktop)
- [Forkgram](https://github.com/forkgram/tdesktop)

### Использованные библиотеки

- [JSON for Modern C++](https://github.com/nlohmann/json)
- [SQLite](https://github.com/sqlite/sqlite)
- [sqlite_orm](https://github.com/fnc12/sqlite_orm)

### Иконки

- [Solar Icon Set](https://www.figma.com/community/file/1166831539721848736)

### Боты

- [TelegramDB](https://t.me/tgdatabase) для получения юзернейма по ID (до закрытия бесплатной версии 2 апреля 2026)
