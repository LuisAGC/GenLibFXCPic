#ifndef KEYPAD_H
#define	KEYPAD_H

#include <stdint.h>
#include <stdbool.h>

#ifdef	__cplusplus
extern "C" {
#endif /* __cplusplus */

    /**
     * Type used to identify a physical key.
     *
     * Override KEYPAD_TYPE before including this header when the keypad
     * hardware needs a larger or application-specific key identifier.
     */
    #ifndef KEYPAD_TYPE
    #define KEYPAD_TYPE uint8_t
    #endif

    /* Forward declaration of the keypad instance type */
    typedef struct KeypadStruct Keypad;

    /**
     * State-handler function called once per tick.
     * State handlers manage transitions and must not be called directly.
     */
    typedef void (*KeypadStateFn)(Keypad *me);

    /**
     * Reads the currently asserted physical key.
     *
     * Return 0 when no key is pressed. All nonzero values are key identifiers.
     */
    typedef KEYPAD_TYPE (*KeypadPhyStateFn)(void);

    /**
     * Called once when a debounced key press becomes stable.
     *
     * @param keyPressed The stable nonzero key identifier.
     */
    typedef void (*KeyPressFn)(KEYPAD_TYPE keyPressed);

    /**
     * A keypad state-machine instance.
     *
     * Declare instances with static or global storage. Initialize all public
     * fields before calling Keypad_Ticker().
     */
    struct KeypadStruct {
        KeypadStateFn currentStateFn;             /**< Internal current state handler */
        KeypadPhyStateFn getKeypadPhysicalStateFn; /**< Required hardware read callback */
        KeyPressFn keyPressCallbackFn;             /**< Required stable-press callback */
        KEYPAD_TYPE lastKeyPressed;                /**< Stable key candidate or 0 */
        uint16_t currentTicks;                     /**< Internal debounce tick count */
        uint16_t stabilizationTicks;               /**< Debounce threshold in ticks */
    };

    /**
     * Internal lifecycle handlers. Applications must not call these directly;
     * use Keypad_Ticker() to drive the state machine.
     */
    void Keypad_Idle(Keypad *me);
    void Keypad_Scan(Keypad *me);
    void Keypad_Pressed_Unstable(Keypad *me);
    void Keypad_Pressed_Stable(Keypad *me);
    void Keypad_Reset(Keypad *me);

    /**
     * Drive the keypad FSM one tick forward.
     *
     * Call periodically at a fixed interval (for example, from a timer ISR or
     * task). The interval determines the time base for stabilizationTicks.
     *
     * @param me Pointer to an initialized Keypad instance.
     *
     * @pre me is non-NULL.
     * @pre currentStateFn, getKeypadPhysicalStateFn, and
     *      keyPressCallbackFn are initialized.
     * @pre lastKeyPressed and currentTicks are initialized to 0.
     */
    void Keypad_Ticker(Keypad *me);


#ifdef	__cplusplus
}
#endif /* __cplusplus */

#endif	/* KEYPAD_H */

