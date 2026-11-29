dotfiles - configs and scripts for my dwm setup
===============================================
Gentoo, 4K at 240Hz, 120 DPI. The Arch version is tagged arch.

The rest lives in its own repos, cloned into ~/src:

    github.com/erbator/dwm
    github.com/erbator/dmenu
    github.com/erbator/st
    github.com/erbator/zsh
    github.com/erbator/nvim     ~/.config/nvim


Installation
------------
Clone to ~/src and symlink:

    xinitrc               ~/.xinitrc
    Xresources            ~/.Xresources
    dmenu-apps            ~/.config/dmenu/apps
    picom, fontconfig,
    gtk-3.0,
    xdg-desktop-portal    ~/.config/<same name>
    scripts/*             ~/.local/bin

mimeapps.list is copied, not linked, since apps rewrite it.


Configuration
-------------
Wallpapers go in ~/Documents/Wallpapers, screenshots are saved to
~/Documents/Screen. dmenu-apps has one "name [command]" per line.
