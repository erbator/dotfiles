cd ~

xrdb -merge ~/.Xresources
$HOME/.local/bin/wallcycle restore
# session bus for apps started from X (spotify hangs without it); portals open windows on this display
[ -n "$DBUS_SESSION_BUS_ADDRESS" ] || eval "$(dbus-launch --sh-syntax --exit-with-x11)"
dbus-update-activation-environment --systemd DISPLAY XAUTHORITY
# Qt: fonts from gtk-3.0/settings.ini, style from Kvantum (MateriaDark)
export QT_QPA_PLATFORMTHEME=gtk3
export QT_STYLE_OVERRIDE=kvantum
~/.local/bin/barstatus --xroot &
# hide the pointer after 5 s without moving (unclutter-xfixes default)
unclutter --timeout 5 &
setxkbmap hu
# monitor off after 5 min idle (DPMS), no screensaver blanking before that
xset s off dpms 0 0 300
exec dwm
