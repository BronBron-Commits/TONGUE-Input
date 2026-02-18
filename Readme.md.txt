T.O.N.G.U.E Input Module

Input subsystem for the T.O.N.G.U.E Engine

TONGUE-Input handles all input from devices such as keyboard, mouse, gamepads, and touch. It is fully decoupled from Renderer, Audio, and Networking, relying only on TONGUE-Core for basic types, event dispatching, and logging.

Responsibilities

Device Abstraction – Unified interface for keyboards, mice, controllers, and touchscreens.

Event Handling – Polling or event-driven input with support for binding actions.

Customizable Bindings – Easy remapping of keys, buttons, and gestures.

Input State Tracking – Current and previous states, axis values, and input buffering.

Cross-Platform Support – Works consistently on Windows, macOS, Linux, and mobile devices.

Project Layout
TONGUE-Input/
├─ include/
│  ├─ InputManager.h     # Central interface for input management
│  ├─ Keyboard.h         # Keyboard-specific events and state
│  ├─ Mouse.h            # Mouse events, movement, and buttons
│  ├─ Gamepad.h          # Controller/gamepad support
│  └─ Touch.h            # Touch and gestures
├─ src/                  # Implementation files
├─ tests/                # Unit and integration tests
├─ examples/             # Sample usage and bindings
└─ CMakeLists.txt        # Build configuration

Guidelines

Keep input device-agnostic wherever possible; avoid renderer-specific calls.

Input events should be lightweight and fast, supporting high-frequency polling.

Maintain clear separation between state querying and event callbacks.

Modules depending on TONGUE-Input (e.g., gameplay, UI) should only interact via the InputManager API.