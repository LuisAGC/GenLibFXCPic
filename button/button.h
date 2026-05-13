#ifndef BUTTON_H
#define BUTTON_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

    /* Forward declaration of the struct type */
    typedef struct ButtonStruct Button;

    /* Callback function type declarations */
    typedef bool (*ButtonPhyStateFn)(void);
    typedef void (*ButtonCallbackFn)(void);

    /**
     * Internal FSM states.
     *
     * Transitions:
     *   IDLE           -> DEBOUNCE_PRESS  : physical press detected
     *   DEBOUNCE_PRESS -> IDLE            : released during debounce (bounce)
     *   DEBOUNCE_PRESS -> PRESSED         : stable press (ticks >= stabilizationTicks)
     *   PRESSED        -> WAIT_RELEASE    : released (short press) or long threshold reached
     *   WAIT_RELEASE   -> IDLE            : physical release detected
     */
    typedef enum {
        BUTTON_STATE_IDLE = 0,       /**< Waiting for a press */
        BUTTON_STATE_DEBOUNCE_PRESS, /**< Debouncing after initial press */
        BUTTON_STATE_PRESSED,        /**< Stable press, counting hold time */
        BUTTON_STATE_WAIT_RELEASE    /**< Waiting for physical release after event */
    } ButtonState;

    /**
     * Configuration parameters passed to Button_Init().
     * All pointer members must remain valid for the lifetime of the Button instance.
     *
     * @note Timing: stabilizationTicks and longPressTicks are expressed in ticks.
     *       If Button_Tick() is called every 1 ms then stabilizationTicks = 20
     *       means a 20 ms debounce window.
     *
     * @note Electrical convention: getPhysicalState must return true when the
     *       button is physically pressed.
     *
     * @note Callback behavior:
     *       - onShortPress fires when the button is released before longPressTicks.
     *       - onLongPress  fires once when hold time reaches longPressTicks while
     *         still pressed.
     *       - onRelease    fires after both short and long press, once the button
     *         is physically released.
     *       Any callback pointer may be NULL to disable it.
     */
    typedef struct {
        ButtonPhyStateFn getPhysicalState;  /**< Required: returns true when pressed */
        ButtonCallbackFn onShortPress;      /**< Called on short press (may be NULL) */
        ButtonCallbackFn onLongPress;       /**< Called on long press (may be NULL) */
        ButtonCallbackFn onRelease;         /**< Called on release (may be NULL) */
        uint16_t stabilizationTicks;        /**< Debounce threshold (>= 1 recommended) */
        uint16_t longPressTicks;            /**< Long-press threshold */
    } ButtonConfig;

    /**
     * Button instance struct.
     * Declare instances with static or global storage — do not allocate on the heap.
     * All fields prefixed with an underscore are internal; do not modify them directly.
     */
    struct ButtonStruct {
        /* --- configuration (set by Button_Init, treat as read-only) --- */
        ButtonPhyStateFn _getPhysicalState;
        ButtonCallbackFn _onShortPress;
        ButtonCallbackFn _onLongPress;
        ButtonCallbackFn _onRelease;
        uint16_t         _stabilizationTicks;
        uint16_t         _longPressTicks;

        /* --- runtime state (internal) --- */
        uint16_t    _currentTicks;
        ButtonState _state;
    };

    /**
     * Initialize a Button instance.
     *
     * Must be called before Button_Tick(). Calling it on an already-running
     * instance resets the FSM to IDLE without firing any callbacks.
     *
     * @param me     Non-NULL pointer to a Button instance.
     * @param config Non-NULL pointer to a filled ButtonConfig.
     *               config->getPhysicalState must not be NULL.
     */
    void Button_Init(Button *me, const ButtonConfig *config);

    /**
     * Drive the button FSM one tick forward.
     *
     * Call this function periodically at a fixed interval (e.g. from a timer
     * ISR or a 1 ms task). The interval determines the time base for
     * stabilizationTicks and longPressTicks.
     *
     * @param me Non-NULL pointer to an initialized Button instance.
     */
    void Button_Tick(Button *me);

    /**
     * Force the FSM back to IDLE immediately, without firing any callbacks.
     *
     * Useful for handling power-save wake-up or module re-initialisation.
     *
     * @param me Non-NULL pointer to an initialized Button instance.
     */
    void Button_ForceReset(Button *me);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* BUTTON_H */

