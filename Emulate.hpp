#pragma once

#include <Geode/Geode.hpp>

// GD 2.2091 no longer handles keys in keyDown / handleKeypress only: the game maps a key
// to an action id and sends it to the top UILayer / EditorUI through handleAction.
// So instead of calling keyDown on those layers, we "type" the vanilla default key into the
// game's own keyboard dispatcher and let the game do the mapping itself.

namespace ck {
    // true while the mod itself is typing a key into the game, so our own listeners ignore it
    inline bool g_emulating = false;

    inline void emulateKey(
        cocos2d::enumKeyCodes key, double timestamp,
        bool shift = false, bool ctrl = false, bool alt = false, bool cmd = false,
        bool press = true, bool release = true
    ) {
        auto d = cocos2d::CCKeyboardDispatcher::get();
        if (!d) return;

        bool oShift = d->getShiftKeyPressed();
        bool oCtrl = d->getControlKeyPressed();
        bool oAlt = d->getAltKeyPressed();
        bool oCmd = d->getCommandKeyPressed();

        d->updateModifierKeys(shift, ctrl, alt, cmd);
        g_emulating = true;
        if (press) d->dispatchKeyboardMSG(key, true, false, timestamp);
        if (release) d->dispatchKeyboardMSG(key, false, false, timestamp);
        g_emulating = false;
        d->updateModifierKeys(oShift, oCtrl, oAlt, oCmd);
    }
}
