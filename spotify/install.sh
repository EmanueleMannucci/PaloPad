#!/bin/bash
# Builds the ad skipping app from skip_spotify_ads.applescript, installs it
# in the Applications folder of the user and opens it in the background.
# Spotify must already be installed.
set -e
DIR="$(cd "$(dirname "$0")" && pwd)"
NAME="Salta Pubblicita Spotify"
APP="$HOME/Applications/$NAME.app"

mkdir -p "$HOME/Applications"

# close the app if it is already running
if pgrep -f "$APP/Contents/MacOS/applet" >/dev/null; then
  osascript -e "quit app \"$NAME\""
fi

# -s = the app stays open after it starts
osacompile -s -o "$APP" "$DIR/skip_spotify_ads.applescript"

# replace the default AppleScript icon
cp "$DIR/icon.icns" "$APP/Contents/Resources/applet.icns"
rm -f "$APP/Contents/Resources/Assets.car"
/usr/libexec/PlistBuddy -c "Delete :CFBundleIconName" "$APP/Contents/Info.plist" 2>/dev/null || true

# sign it locally again, because the icon has changed
codesign --force -s - "$APP"
touch "$APP"
open -g "$APP"

echo "Installed: $APP"
echo "If macOS asks for permission to control Spotify, click Allow."
