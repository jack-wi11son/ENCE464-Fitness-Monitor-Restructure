# Naming Conventions

To keep our codebase consistent and readable, please follow these naming conventions:

## File Names
- Use all lowercase letters.
- Separate words with underscores.
- **Example:** `button_manager.c`, `step_counter_main.h`

## Typedefs
- Use `camelCase_t` for typedef names.
- **Example:** `vector3_t`, `deviceStateInfo_t`

## Structs
- Use `camelCase_t` for struct names.
- **Example:** `commandStruct`

## Enums
- Use all uppercase letters with underscores for enum values.
- **Example:** `STATE_IDLE`, `DISPLAY_STEPS`
- Use `camelCase_t` for enum typedef names.
- **Example:** `displayMode_t`, `displayUnits_t`

## Variables
- Use camelCase for variable names.
- **Example:** `longPressCount`, `swState`, `deviceStateInfo`

## Defines
- Use all uppercase letters with underscores for defined values.
- **Example:** `STEP_SIZE`, `MS_PER_SECOND`

## Functions
- Use PascalCase (capitalize the first letter of each word) and verb first then module name.
- **Example:** `InitButtons()`, `UpdateStateButton()`.

---

**Following these conventions makes our code easier to read, maintain, and collaborate on. Thank you!**