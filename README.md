# BetrockPlusPlus ViaVersion (experiment)

Experimental patch + example addon for [BetrockPlusPlus](https://github.com/OpenBetaGroup/BetrockPlusPlus)
adding a raw `handshake` event to the addon API (v7 -> v8).

**Goal:** investigate whether a ViaVersion-style translation layer
(Beta 1.7.x, protocol 14 -> 1.9, protocol 107). As of addon API v7 it is not, as
addons will only receive game events and have no access to packets or sockets, and a 1.9 client's
The first byte (a VarInt length) does not correspond to a valid Beta `PreLogin` ID

> **Status:** proof of concept. It merely *observes* the first few bytes of a connection.
Of course, it doesn't currently allow addons to consume bytes, send replies or perform any translation.
This is **not** a functional 1.9 compatibility layer (yet)

## What the patch changes

`patches/0001-add-handshake-event.patch` (3 files):

| File | Change |
|------|--------|
| `include/addon_api.h` | New `bp_handshake_event {data, length}`, new `bp_addon_events.handshake` callback (appended at the end of the struct), `ADDON_API_VERSION` 7 -> 8, `#include <stddef.h>` |
| `src/bpp_shared/networking/network_stream.h` | `PeekData()` / `PeekSize()` (read-only view of unconsumed bytes) |
| `src/bpp_server/player_conn/server_pconnstate_manager.cpp` | `HandleHandshake()` broadcasts `handshake` before reading the packet ID |

The event triggers on every tick as long as a connection remains in the `Handshaking` state.
The state means that a single connection can log multiple times, each time showing fewer bytes.
The server uses one byte for each tick it doesn't recognize. The first call
has the full data

## Repository layout

```
addons/sniff/sniff.c   example addon: logs the first bytes of each connection
patches/               patch for BetrockPlusPlus
tools/                 fake 1.9 handshake sender (Python 3)
CMakeLists.txt         builds the addon as a shared module
```

## Build and test

```bash
# patch and build BetrockPlusPlus (see its BUILDING.md)
git clone --recurse-submodules https://github.com/OpenBetaGroup/BetrockPlusPlus
cd BetrockPlusPlus
git apply ../bpp-hndshake-sniff/patches/0001-add-handshake-event.patch
# ...build the server as usual...

# build the addon
cd ../bpp-hndshake-sniff
cmake -S . -B build -DBPP_DIR=../BetrockPlusPlus
cmake --build build              # -> build/addons/sniff.so (sniff.dll on Windows)

# install and run
mkdir -p <server dir>/addons
cp build/addons/sniff.so <server dir>/addons/
# start the server, then:
python3 tools/m-handshake.py 127.0.0.1 25565
```

Expected server log:

```
[INFO] [Sniff] Handshake (16 bytes): 0F 00 6B 09 31 32 37 2E 30 2E 30 2E 31 63 DD 02
[INFO] [Sniff] Handshake (15 bytes): 00 6B 09 31 32 ...
```

`0F` = packet length (VarInt), `00` = packet ID, `6B` = protocol 107 (1.9). A real Beta client starts with `02`.
Tested on Ubuntu 24.04, GCC 13.3, against a clone of BetrockPlusPlus

## What a real 1.9 layer still needs

1. **Consume/replace the connection.** Events to claim a connection, assume control
its read buffer, and write raw bytes back (or a per-session packet translator
 hook in `NetworkStream`)
2. **Netty** Framing protocol using VarInt lengths and IDs, including handshake, status and login
 states, and compression
3. **Translating** Packets between Play protocol 14 and 107; chunks (up to 16x16x256
 palettes vs. Beta's 16x128 columns), block/item IDs and metadata, entity
 spawn/metadata, inventory/windows, movement, chat (JSON), etc
4. **1.9 combat/offhand/etc.** TBD how to handle unmapped Beta functionality

## License

BetrockPlusPlus is AGPL-3.0-only; this addon and patch are meant to be compatible with it
(`SPDX-License-Identifier: AGPL-3.0-only`)
