#include <Geode/binding/LevelEditorLayer.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/modify/EditorPauseLayer.hpp>
#include <Geode/ui/GeodeUI.hpp>
#include "Emulate.hpp"

using namespace geode::prelude;

struct $modify(EditorPauseLayer) {
    void customSetup() {
        EditorPauseLayer::customSetup();

        this->addEventListener(
            KeybindSettingPressedEventV3(Mod::get(), "unpause-level"),
            [this](Keybind const& id, bool down, bool repeat, double timestamp) {
                if (ck::g_emulating) return ListenerResult::Propagate;
                // fix for spacebar crash on mac (robtop use after free)
                auto ref = Ref(this);
                if (!repeat && down) {
                    log::debug("[CustomKeybinds] pressed 'unpause-level' (editor pause menu)");
                    this->onResume(nullptr);
                    return ListenerResult::Stop;
                }
                return ListenerResult::Propagate;
            }
        );
    }
};

struct $modify(EditorUI) {
    static inline int platformButton() {
        return 1;
    }

    bool init(LevelEditorLayer* lel) {
        if (!EditorUI::init(lel))
            return false;

        Loader::get()->queueInMainThread([this, lel] {
            log::info("[CustomKeybinds] editor keybinds registered");
            // handled in uilayer now
            /*this->defineKeybind("jump-p1", [lel](bool down, bool repeat, double timestamp) {
                if (!repeat && lel->m_playbackMode == PlaybackMode::Playing) {
                    lel->queueButton(platformButton(), down, false, timestamp);
                    return ListenerResult::Stop;
                }
                return ListenerResult::Propagate;
            });
            this->defineKeybind("jump-p2", [lel](bool down, bool repeat, double timestamp) {
                if (!repeat && lel->m_playbackMode == PlaybackMode::Playing) {
                    lel->queueButton(platformButton(), down, true, timestamp);
                    return ListenerResult::Stop;
                }
                return ListenerResult::Propagate;
            });*/
            this->defineKeybind("move-left-p1", [lel](bool down, bool repeat, double timestamp) {
                if (!repeat && lel->m_playbackMode == PlaybackMode::Playing) {
                    lel->queueButton(static_cast<int>(PlayerButton::Left), down, false, timestamp);
                    return ListenerResult::Stop;
                }
                return ListenerResult::Propagate;
            });
            this->defineKeybind("move-right-p1", [lel](bool down, bool repeat, double timestamp) {
                if (!repeat && lel->m_playbackMode == PlaybackMode::Playing) {
                    lel->queueButton(static_cast<int>(PlayerButton::Right), down, false, timestamp);
                    return ListenerResult::Stop;
                }
                return ListenerResult::Propagate;
            });
            this->defineKeybind("move-left-p2", [lel](bool down, bool repeat, double timestamp) {
                if (!repeat && lel->m_playbackMode == PlaybackMode::Playing) {
                    lel->queueButton(static_cast<int>(PlayerButton::Left), down, true, timestamp);
                    return ListenerResult::Stop;
                }
                return ListenerResult::Propagate;
            });
            this->defineKeybind("move-right-p2", [lel](bool down, bool repeat, double timestamp) {
                if (!repeat && lel->m_playbackMode == PlaybackMode::Playing) {
                    lel->queueButton(static_cast<int>(PlayerButton::Right), down, true, timestamp);
                    return ListenerResult::Stop;
                }
                return ListenerResult::Propagate;
            });
            this->defineKeybind("build-mode", [this](double timestamp) {
                this->passThroughKeyDown(KEY_One, timestamp);
            });
            this->defineKeybind("edit-mode", [this](double timestamp) {
                this->passThroughKeyDown(KEY_Two, timestamp);
            });
            this->defineKeybind("delete-mode", [this](double timestamp) {
                this->passThroughKeyDown(KEY_Three, timestamp);
            });
            this->defineKeybind("rotate-ccw", [this](bool repeat, double timestamp) {
                this->passThroughKeyDown(KEY_Q, timestamp);
            });
            this->defineKeybind("rotate-cw", [this](bool repeat, double timestamp) {
                this->passThroughKeyDown(KEY_E, timestamp);
            });
            this->defineKeybind("flip-x", [this](bool repeat, double timestamp) {
                this->passThroughKeyDown(KEY_Q, timestamp, KeyboardModifier::Alt);
            });
            this->defineKeybind("flip-y", [this](bool repeat, double timestamp) {
                this->passThroughKeyDown(KEY_E, timestamp, KeyboardModifier::Alt);
            });
            this->defineKeybind("delete", [this](double timestamp) {
                this->passThroughKeyDown(KEY_Delete, timestamp);
            });
            this->defineKeybind("undo", [this](bool repeat, double timestamp) {
                this->passThroughKeyDown(KEY_Z, timestamp, KeyboardModifier::Control);
            });
            this->defineKeybind("redo", [this](bool repeat, double timestamp) {
                this->passThroughKeyDown(KEY_Z, timestamp, KeyboardModifier::Control | KeyboardModifier::Shift);
            });
            this->defineKeybind("deselect-all", [this](double timestamp) {
                this->passThroughKeyDown(KEY_D, timestamp, KeyboardModifier::Alt);
            });
            this->defineKeybind("copy", [this](double timestamp) {
                this->passThroughKeyDown(KEY_C, timestamp, KeyboardModifier::Control);
            });
            this->defineKeybind("paste", [this](bool repeat, double timestamp) {
                this->passThroughKeyDown(KEY_V, timestamp, KeyboardModifier::Control);
            });
            this->defineKeybind("copy-paste", [this](bool repeat, double timestamp) {
                this->passThroughKeyDown(KEY_D, timestamp, KeyboardModifier::Control);
            });
            this->defineKeybind("toggle-rotate", [this](double timestamp) {
                this->passThroughKeyDown(KEY_R, timestamp);
            });
            this->defineKeybind("toggle-transform", [this](double timestamp) {
                this->passThroughKeyDown(KEY_T, timestamp, KeyboardModifier::Control);
            });
            this->defineKeybind("toggle-free-move", [this](double timestamp) {
                this->passThroughKeyDown(KEY_F, timestamp);
            });
            this->defineKeybind("toggle-swipe", [this](double timestamp) {
                this->passThroughKeyDown(KEY_T, timestamp);
            });
            this->defineKeybind("toggle-snap", [this](double timestamp) {
                this->passThroughKeyDown(KEY_G, timestamp);
            });
            this->defineKeybind("playtest", [this](double timestamp) {
                this->passThroughKeyDown(KEY_Enter, timestamp);
            });
            this->defineKeybind("playback-music", [this](double timestamp) {
                // RobTop broke this in 2.2, which makes it trigger the playtest keybind
                // this->passThroughKeyDown(KEY_Enter, KeyboardModifier::Control);
                EditorUI::onPlayback(nullptr);
            });
            this->defineKeybind("prev-build-tab", [this](bool repeat, double timestamp) {
                // not passthrough because this is different from vanilla
                auto t = m_selectedTab - 1;
                if (t < 0) {
                    t = m_tabsArray->count() - 1;
                }
                this->selectBuildTab(t);
            });
            this->defineKeybind("next-build-tab", [this](bool repeat, double timestamp) {
                // not passthrough because this is different from vanilla
                auto t = m_selectedTab + 1;
                if (t > static_cast<int>(m_tabsArray->count() - 1)) {
                    t = 0;
                }
                this->selectBuildTab(t);
            });
            this->defineKeybind("next-layer", [this](bool repeat, double timestamp) {
                this->passThroughKeyDown(KEY_Right, timestamp);
            });
            this->defineKeybind("prev-layer", [this](bool repeat, double timestamp) {
                this->passThroughKeyDown(KEY_Left, timestamp);
            });
            this->defineKeybind("scroll-up", [this](bool repeat, double timestamp) {
                this->moveGamelayer({ .0f, 10.f });
            });
            this->defineKeybind("scroll-down", [this](bool repeat, double timestamp) {
                this->moveGamelayer({ .0f, -10.f });
            });
            this->defineKeybind("zoom-in", [this](bool repeat, double timestamp) {
                this->zoomIn(nullptr);
            });
            this->defineKeybind("zoom-out", [this](bool repeat, double timestamp) {
                this->zoomOut(nullptr);
            });
            this->defineKeybind("move-obj-left", [this](bool repeat, double timestamp) {
                this->passThroughKeyDown(KEY_A, timestamp);
            });
            this->defineKeybind("move-obj-right", [this](bool repeat, double timestamp) {
                this->passThroughKeyDown(KEY_D, timestamp);
            });
            this->defineKeybind("move-obj-up", [this](bool repeat, double timestamp) {
                this->passThroughKeyDown(KEY_W, timestamp);
            });
            this->defineKeybind("move-obj-down", [this](bool repeat, double timestamp) {
                this->passThroughKeyDown(KEY_S, timestamp);
            });
            this->defineKeybind("move-obj-left-small", [this](bool repeat, double timestamp) {
                this->passThroughKeyDown(KEY_A, timestamp, KeyboardModifier::Shift);
            });
            this->defineKeybind("move-obj-right-small", [this](bool repeat, double timestamp) {
                this->passThroughKeyDown(KEY_D, timestamp, KeyboardModifier::Shift);
            });
            this->defineKeybind("move-obj-up-small", [this](bool repeat, double timestamp) {
                this->passThroughKeyDown(KEY_W, timestamp, KeyboardModifier::Shift);
            });
            this->defineKeybind("move-obj-down-small", [this](bool repeat, double timestamp) {
                this->passThroughKeyDown(KEY_S, timestamp, KeyboardModifier::Shift);
            });
            this->defineKeybind("lock-preview", [this](double timestamp) {
                this->passThroughKeyDown(KEY_F1, timestamp);
            });
            this->defineKeybind("unlock-preview", [this](double timestamp) {
                this->passThroughKeyDown(KEY_F2, timestamp);
            });
            this->defineKeybind("toggle-preview-mode", [this](double timestamp) {
                this->passThroughKeyDown(KEY_F3, timestamp);
            });
            this->defineKeybind("toggle-particle-icons", [this](double timestamp) {
                this->passThroughKeyDown(KEY_F4, timestamp);
            });
            this->defineKeybind("toggle-editor-hitboxes", [this](double timestamp) {
                this->passThroughKeyDown(KEY_F5, timestamp);
            });
            this->defineKeybind("toggle-hide-invisible", [this](double timestamp) {
                this->passThroughKeyDown(KEY_F6, timestamp);
            });
            this->defineKeybind("toggle-link-controls", [this](double timestamp) {
                this->passThroughKeyDown(KEY_F7, timestamp);
            });
            this->defineKeybind("toggle-trace-in", [this](double timestamp) {
                this->passThroughKeyDown(KEY_F8, timestamp);
            });
            this->defineKeybind("toggle-trace-out", [this](double timestamp) {
                this->passThroughKeyDown(KEY_F9, timestamp);
            });
            for (size_t i = 0; i < 10; i += 1) {
                auto key = static_cast<enumKeyCodes>(KEY_Zero + i);
                this->defineKeybind(fmt::format("save-editor-position-{}", i), [this, key](double timestamp) {
                    this->passThroughKeyDown(key, timestamp, KeyboardModifier::Control);
                });
                this->defineKeybind(fmt::format("load-editor-position-{}", i), [this, key](double timestamp) {
                    this->passThroughKeyDown(key, timestamp, KeyboardModifier::Alt);
                });
            }
            this->defineKeybind("pan-editor", [this, lel](bool down, bool repeat, double timestamp) {
                if (!repeat && lel->m_playbackMode != PlaybackMode::Playing) {
                    // press Space on down, release it on up
                    ck::emulateKey(KEY_Space, timestamp, false, false, false, false, down, !down);
                    return ListenerResult::Stop;
                }
                return ListenerResult::Propagate;
            });
        });

        return true;
    }

    // popups are frequently in use, and we don't want keybinds to interfere with them
    bool isTopLevel() {
        if (CCIMEDispatcher::sharedDispatcher()->hasDelegate()) return false;

        if (auto handler = static_cast<CCKeyboardHandler*>(CCKeyboardDispatcher::get()->m_pDelegates->lastObject())) {
            // fix the pointer for comparison
            return static_cast<CCKeyboardDelegate*>(this) == handler->m_pDelegate;
        }

        return true;
    }

    void defineKeybind(std::string id, CopyableFunction<bool(bool, bool, double)> callback) {
        std::string name = id;
        this->addEventListener(
            KeybindSettingPressedEventV3(Mod::get(), std::move(id)),
            [name = std::move(name), callback = std::move(callback), this](Keybind const& keybind, bool down, bool repeat, double timestamp) {
                if (ck::g_emulating) return false;
                if (!isTopLevel()) return false;
                if (down && !repeat) {
                    log::debug("[CustomKeybinds] pressed '{}' (editor)", name);
                }
                return callback(down, repeat, timestamp);
            }
        );
    }

    void defineKeybind(std::string id, CopyableFunction<void(bool, double)> callback) {
        std::string name = id;
        this->addEventListener(
            KeybindSettingPressedEventV3(Mod::get(), std::move(id)),
            [name = std::move(name), callback = std::move(callback), this](Keybind const& keybind, bool down, bool repeat, double timestamp) {
                if (ck::g_emulating) return ListenerResult::Propagate;
                if (down) {
                    if (!isTopLevel()) return ListenerResult::Propagate;
                    if (!repeat) {
                        log::debug("[CustomKeybinds] pressed '{}' (editor)", name);
                    }

                    callback(repeat, timestamp);
                    return ListenerResult::Stop;
                }
                return ListenerResult::Propagate;
            }
        );
    }

    void defineKeybind(std::string id, CopyableFunction<void(double)> callback) {
        std::string name = id;
        this->addEventListener(
            KeybindSettingPressedEventV3(Mod::get(), std::move(id)),
            [name = std::move(name), callback = std::move(callback), this](Keybind const& keybind, bool down, bool repeat, double timestamp) {
                if (ck::g_emulating) return ListenerResult::Propagate;
                if (!repeat && down) {
                    if (!isTopLevel()) return ListenerResult::Propagate;
                    log::debug("[CustomKeybinds] pressed '{}' (editor)", name);

                    callback(timestamp);
                    return ListenerResult::Stop;
                }
                return ListenerResult::Propagate;
            }
        );
    }

    // types the vanilla default key (plus modifiers) into the game, which maps it to the right action
    void passThroughKeyDown(enumKeyCodes key, double timestamp, KeyboardModifier modifiers = KeyboardModifier::None) {
        ck::emulateKey(
            key, timestamp,
            bool(modifiers & KeyboardModifier::Shift),
            bool(modifiers & KeyboardModifier::Control),
            bool(modifiers & KeyboardModifier::Alt),
            bool(modifiers & KeyboardModifier::Super)
        );
    }
};
