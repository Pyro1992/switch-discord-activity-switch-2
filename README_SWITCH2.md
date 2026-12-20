# Switch Discord Activity – Switch 2 (kaiHEN) port

Port by [Pyro1992](https://github.com/Pyro1992) of [saekaze/switch-discord-activity](https://github.com/saekaze/switch-discord-activity) 1.1.10 for the **Nintendo Switch 2 running kaiHEN**. The Switch 1 version is unchanged: everything Switch 2 is behind `__SWITCH2__`.

*Deutsch weiter unten.*

<p align="center">
  <img src="docs/switch2/discord-status.png" alt="Discord status: Mario Kart World on Nintendo Switch 2" width="420"><br>
  <em>Your Discord status, with the game's icon from Nintendo's store</em>
</p>

<p align="center">
  <img src="docs/switch2/overlay.jpg" alt="The overlay in Ultrahand on Switch 2 (German)" width="300"><br>
  <em>The overlay in Ultrahand for Switch 2 (experimental), here in German</em>
</p>

## What's in it

| Part | File on the SD card | What it does |
|---|---|---|
| Plugin | `kaihen/plugins/switch-discord-activity/switch-discord-activity.nso` | Runs in the background as a kaiHEN plugin and sets your Discord status |
| App | `switch/switch-discord-activity/switch-discord-activity.nro` | Log in once (QR code), settings, *Prepare icons*, diagnostics. English / German |
| Overlay (**experimental**) | `switch/.overlays/switch-discord-activity.ovl` | Every setting in-game, plus *Restart module*. **Needs Ultrahand for Switch 2, not officially released yet** (see below) |

## Install

1. Copy the `kaihen` and `switch` folders from the release zip to the root of the SD card.
2. Restart the console and start kaiHEN (it starts the plugin by itself).
3. Open **Discord Activity** from the Homebrew Menu → *Log in with Discord* → scan the QR code with your phone (same Wi-Fi) → tap *Authorize* in Discord.
4. *Prepare icons* → **[Y] From scratch** once.
5. Start a game. In Discord: *Settings → Activity Privacy → share your activity*.

## The overlay is experimental: it needs Ultrahand

The overlay is built with [ppkantorski's libultrahand](https://github.com/ppkantorski/libultrahand) (`nx2-develop`) and runs in **Ultrahand for Switch 2**. At the time of this release there is **no official Ultrahand release for Switch 2**: you have to build Ultrahand / nx-ovlloader for Switch 2 yourself to use the overlay. The plugin and the app work without it.

## What's different from the Switch 1 version

- **kaiHEN plugin** instead of an Atmosphère sysmodule: started by HEN, stops and restarts cleanly from Ultrahand / the overlay.
- **The running game comes from kaiHEN** (`pluginRunningApplication`): pm:dmnt doesn't report it on Switch 2.
- **"on Nintendo Switch 2"** on Discord.
- **Icons:** the Switch 2 reports every game with a `04…` ID (Switch 1 games too). Icons come from **Nintendo's US store** first (the store pages are looked up through public DNS, 1.1.1.1 / 8.8.8.8, as SeedSwap does, because modded consoles usually block Nintendo in their own DNS; only the public web page is fetched, no console certificate or account), then **tinfoil** under the matching `0100…` ID, then the game's own icon uploaded. Discord doesn't show icons uploaded to catbox, so that is only the last resort.
- **App without SDL2** (there is none for Switch 2): a text UI with the QR code drawn in blocks. Languages English / German.
- **No self-update** on Switch 2 (the published files are the Switch 1 ones).
- Diagnostics: `sdmc:/switchrpc_log.txt` (plugin), `sdmc:/config/switchrpc-store-log.txt` (store lookups of the last *Prepare icons*).

## Tested with

Nintendo Switch 2, kaiHEN built from ppkantorski's tree (December 2026), Ultrahand for Switch 2 built from ppkantorski's `nx2-develop`.

## Building

devkitPro with the Switch 2 homebrew toolchain (libounce with its `switch2_rules`, libkaihen / libkaihen_plugin):

```sh
git submodule update --init                       # libultrahand for the overlay
make -C sysmodule -f Makefile.switch2             # plugin  -> switch-discord-activity.nso
make -C app-switch2                               # app     -> switch-discord-activity.nro
make -C overlay-switch2 SWITCH2=1                 # overlay -> switch-discord-activity.ovl
```

curl is devkitPro's Switch portlib (its TLS is the console's ssl service, which libounce serves), json-c the Switch 2 portlib.

## Credits

- [saekaze](https://github.com/saekaze) – Switch Discord Activity, which this is a port of
- [llsc12](https://github.com/llsc12) – [SwitchRPC](https://github.com/llsc12/SwitchRPC), which that is based on (and the Discord application / login page it uses)
- [ppkantorski](https://github.com/ppkantorski) – libultrahand / Ultrahand, and the kaiHEN build this was tested with
- The kaiHEN and libounce developers – kaiHEN, libounce, libkaihen
- SeedSwap – the idea to get icons from Nintendo's US store through public DNS
- Switch 2 port: [Pyro1992](https://github.com/Pyro1992)

---

## Deutsch

Port von [saekaze/switch-discord-activity](https://github.com/saekaze/switch-discord-activity) für die **Switch 2 mit kaiHEN**, von [Pyro1992](https://github.com/Pyro1992).

**Installieren:** `kaihen` und `switch` aus dem Release-Zip ins SD-Hauptverzeichnis kopieren, Konsole neu starten und kaiHEN starten. Danach die App **Discord Activity** im hbmenu öffnen → *Mit Discord anmelden* → QR-Code mit dem Handy scannen (gleiches WLAN) → in Discord *Autorisieren*. Einmal *Icons vorbereiten* → **[Y] Von vorn**. In Discord unter *Einstellungen → Aktivitäts-Privatsphäre* das Teilen der Aktivität einschalten.

**Overlay (experimentell):** braucht **Ultrahand für die Switch 2**. Das gibt es zum Zeitpunkt dieses Releases noch nicht offiziell, man muss es selbst bauen (ppkantorskis `nx2-develop`). Plugin und App laufen auch ohne Overlay.

**Getestet** auf der Switch 2 mit kaiHEN aus ppkantorskis Stand (Dezember 2026).
