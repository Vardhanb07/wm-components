# installation

```bash
meson setup build
meson configure build -Dbuildtype=release -Dprefix=~/.local
meson install -C build
```

This will install binary in `~/.local/bin`

# uninstallation

```bash
cd ~/.local/bin
rm vwifimanager
```

# how it looks

# deps

- gtkmm(gtk4)

# note

Installation requires deps
