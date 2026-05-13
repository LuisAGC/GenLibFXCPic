#include "button.h"
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

    /* Saturating increment: stops at UINT16_MAX instead of wrapping around. */
    static void Button_IncrementTicks(Button *me)
    {
        if (me->_currentTicks < UINT16_MAX) {
            me->_currentTicks++;
        }
    }

    void Button_Init(Button *me, const ButtonConfig *config)
    {
        if (me == NULL || config == NULL || config->getPhysicalState == NULL) {
            return;
        }

        me->_getPhysicalState   = config->getPhysicalState;
        me->_onShortPress       = config->onShortPress;
        me->_onLongPress        = config->onLongPress;
        me->_onRelease          = config->onRelease;
        me->_stabilizationTicks = config->stabilizationTicks;
        me->_longPressTicks     = config->longPressTicks;
        me->_currentTicks       = 0U;
        me->_state              = BUTTON_STATE_IDLE;
    }

    void Button_ForceReset(Button *me)
    {
        if (me == NULL) {
            return;
        }
        me->_currentTicks = 0U;
        me->_state        = BUTTON_STATE_IDLE;
    }

    void Button_Tick(Button *me)
    {
        if (me == NULL) {
            return;
        }

        bool pressed = me->_getPhysicalState();

        switch (me->_state) {
            case BUTTON_STATE_IDLE:
                /* Wait for a press event. */
                if (pressed) {
                    me->_currentTicks = 0U;
                    me->_state = BUTTON_STATE_DEBOUNCE_PRESS;
                }
                break;

            case BUTTON_STATE_DEBOUNCE_PRESS:
                /* Debounce: count ticks while pressed; reset on bounce. */
                if (!pressed) {
                    /* Released before stabilization — treat as bounce. */
                    me->_currentTicks = 0U;
                    me->_state = BUTTON_STATE_IDLE;
                } else {
                    Button_IncrementTicks(me);
                    if (me->_currentTicks >= me->_stabilizationTicks) {
                        me->_currentTicks = 0U;
                        me->_state = BUTTON_STATE_PRESSED;
                    }
                }
                break;

            case BUTTON_STATE_PRESSED:
                /* Stable press: count hold time; classify on release or timeout. */
                if (!pressed) {
                    /* Released before long-press threshold — short press. */
                    if (me->_onShortPress != NULL) {
                        me->_onShortPress();
                    }
                    me->_state = BUTTON_STATE_WAIT_RELEASE;
                } else {
                    Button_IncrementTicks(me);
                    if (me->_currentTicks >= me->_longPressTicks) {
                        /* Long-press threshold reached while still held. */
                        if (me->_onLongPress != NULL) {
                            me->_onLongPress();
                        }
                        me->_state = BUTTON_STATE_WAIT_RELEASE;
                    }
                }
                break;

            case BUTTON_STATE_WAIT_RELEASE:
                /* Wait until the button is physically released. */
                if (!pressed) {
                    me->_currentTicks = 0U;
                    if (me->_onRelease != NULL) {
                        me->_onRelease();
                    }
                    me->_state = BUTTON_STATE_IDLE;
                }
                break;

            default:
                /* Should never reach here; recover gracefully. */
                me->_currentTicks = 0U;
                me->_state = BUTTON_STATE_IDLE;
                break;
        }
    }

#ifdef __cplusplus
}
#endif /* __cplusplus */
