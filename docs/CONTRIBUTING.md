# Contributing

### Code Guidelines

#### General

- Lines should not exceed `130` characters. Longer lines should be split across multiple lines whenever possible.
- Use `nullptr` instead of `0` when assigning or comparing pointers, unless strictly necessary.
- Use the `.cpp`/`.hpp` extension for C++ files, the `.c`/`.h` extension for C files and the `.s` extension for ASM files.
  - An exception applies to files whose names have been identified through debug information, in which case the original filename and extension must be preserved.
- The preferred indentation style is [One True Brace](https://en.wikipedia.org/wiki/Indentation_style#One_True_Brace), with the following exceptions:
  - Empty code blocks must occupy a single line.
  - Long or complex if statements must be formatted with each condition on its own line. The first condition must be placed on a separate line from the if, and the closing parenthesis must also be on its own line:
    ```cpp
    if (
        conditionA &&
        conditionB &&
        conditionC
    ) {
        // ...
    }
    ```
- Avoid magic numbers whenever possible. Use enumerations or defines to give values meaningful names and make their purpose clear.
- Array sizes and indices should use their corresponding enumerations or defines instead of hardcoded values, ensuring they stay synchronized when entries are added or removed:
    ```cpp
    // Good
    enum Animation_e {
        idle,
        walk,
        run,
        ANIM_COUNT
    };

    const char *scAnimationNames[ANIM_COUNT] = {
        "idle", "walk", "run"
    };

    const char *name = scAnimationNames[run];

    // Bad
    const char *scAnimationNames[3] = {
        "idle", "walk", "run"
    };

    const char *name = scAnimationNames[2];
    ```
- In general, keep the code flexible and reusable. One of the project's objectives is to provide a codebase that modders can use and build upon, rather than merely reproducing the original implementation. Avoid unnecessarily restrictive assumptions and hardcoded behaviour.

#### Headers

- Use forward-declared types when possible.
- At the top of every header place:

    ```cpp
    #pragma once
    ```

#### Includes

- For includes use:

    ```cpp
    #include <...>
    ```

    (These are relative to the `include` folder.)

#### Names

- Names for known symbols should match **exactly**, including typos.
- Member variables must be prefixed with `m` (and `p` if they're a pointer).
- Static member variables must be prefixed with `s` (and `p` if they're a pointer).
- Static local variables must be prefixed with `s` (and `c` if they are const).
- The above rules can be ignored if the existing symbol differs.
- Functions with no known symbol must use **camelCase**.

#### Types

- Pointer/reference types must have the asterisk/ampersand near the variable name:

    ```cpp
    int *pValue;
    int &value;
    ```

- Use C style casts to cast a type to another, and always leave a space between the cast and the value being cast:

    ```cpp
    int *value = (int *) someValue;
    ```

- Use the `BOOL` type whenever an integer value is expected to represent a boolean.
- Use the `size_t` type instead of `unsigned long` (or its typedefs) when the value represents a size.

#### Constants

- Constants with a significant impact on gameplay must be declared and used appropriately:
  - If a constant is used in more than one compilation unit, it must be placed in the appropriate header inside the `constants/` directory.
  - Otherwise, place it in the appropriate header file.
- When a constant defined in another header is used throughout the game, include its defining header in the appropriate constants header and expose it through a project-wide define when appropriate. This avoids repeatedly including the original header or referencing long, implementation-specific names.
- Japanese text strings **must** be placed in `constants/sjis_constants.h`.

#### Enumerations

- Unless an official symbol says otherwise, the enumeration tag should be in PascalCase with the suffix `_e`.
- Enumeration identifiers should be all uppercase.
  - An exception applies to identifiers representing strings, such as animation names. In these cases, the above rule does not apply.
- Global enumeration identifiers must be prefixed. Prefixing class enumeration identifiers is optional and should be done when it improves readability or prevents ambiguity.

#### Comments

- Code comments should begin with an uppercase letter and usually not end in a period.
- Place comments that could not have been in the original code between square brackets. This rule does not apply to documentation comments, which should use the appropriate Doxygen commands instead. Examples include:
   - `// Parameters that can be set to configure the behaviour of the base. [These are the sprite data fields in Reggie].`
   - `// [TODO: is this an integer or an enum?]`

#### Classes / Structs

- In game code, class names must have the `_c` suffix and struct names must have the `_s` suffix, unless an official symbol specifies otherwise.
- When referencing a class member, do **not** use `this->` unless required for compilation.
- Functions that override a virtual function of a base class must be marked with `override`. Do not use `override` for destructors.
  - For virtual states that override a state of a base class, use `STATE_VIRTUAL_FUNC_DECLARE_OVERRIDE` instead of `STATE_VIRTUAL_FUNC_DECLARE`.
- Try to use constructor initializers as much as possible.
- Class members must be placed in the following order:
  - Nested Classes / Structures / Enumerations
  - Functions (place static ones last)
  - Variables (place static ones last)
  - Friends

- Functions for classes must be placed in the following order:
  - Constructor
  - Destructor (unless virtual)
  - Operators (unless virtual)
  - Virtual Functions
  - Member Functions (place static ones last)

- Set appropriate access modifiers for each member. Within each category listed above, place the entries in the following order:
  - Public
  - Protected
  - Private

- If the virtual functions do not follow the ordering conventions, the above rules can be ignored.

### Documentation

Doxygen is used for generating documentation:
- Do **not** document inline getters/setters unless their logic is complex, document the corresponding variables instead.
- Documenting not yet decompiled code is not necessary.
- Detailed write-ups and explanations must be placed in the `docs` folder rather than directly in headers. This helps keeping headers concise.
  - The directory structure inside `docs` must mirror the structure of the `include` folder. Documentation files must use the `.dox` extension.

#### Formatting
- Use `@` to begin Doxygen commands.
- Documentation comments should generally begin with an uppercase letter and end with a period.
- When documenting functions, prefer the third person. When referring to variables or arguments, use appropriate articles where possible:

  ```cpp
  /// @brief The unused sunken ship world map actor.
  /// @ingroup bases
  /// @paramtable
  /// @unused
  class daWmSinkShip_c : public dWmObjActor_c {
  public:
      daWmSinkShip_c(); ///< @copydoc dWmObjActor_c::dWmObjActor_c
      ~daWmSinkShip_c(); ///< @copydoc dWmObjActor_c::~dWmObjActor_c

      // [...]

      void createModel(); ///< Initializes the resources for the actor.
      void calcModel(); ///< Updates the model's transformation matrix.

      dHeapAllocator_c mAllocator; ///< The allocator.
      m3d::smdl_c mModel; ///< The model.
  };
  ```

- For functions which require a decently long explanation, and/or documentation for the parameters and return values, use multiline comments, like this:
  ```cpp
  /**
   * @brief Instantiates a base under a parent base.
   *
   * @param profName The profile name.
   * @param parent The base's parent.
   * @param param The base's parameters.
   * @param groupType The base's group type.
   * @return A pointer to the instantiated base.
   */
  ```

- If the functionality is rather obvious, please still write a short comment. You can use single-line comments:
  ```cpp
  /// @brief Requests deletion of the base.
  void deleteRequest();
  ```

  Or, if it looks better, you may also use inline comments:
  ```cpp
  virtual int create(); ///< Creates the base.
  virtual int preCreate(); ///< Code to be executed before create().
  virtual void postCreate(MAIN_STATE_e state); ///< Code to be executed after create().
  ```

#### Commands
- Use `@ingroup` to properly categorize documented content and organize the generated documentation.
- Use `@decompnote` or `@todo` to mark comments that would not be in the original documentation.
- If no official symbol has been identified for a class or function, report this using the `@unofficial` command.
  - For classes with an unknown name, it is not necessary to add `@unofficial` to each member.
  - Do not add `@unofficial` to members that are known not to appear in any symbol. For example, this applies to class enumerations when all possible symbols for the class have already been extracted.
- If something in the code is confirmed to be unused, report this using the `@unused` command.
  - An element can be considered unused in several ways:
    - The element is never accessed.
    - Its value is assigned but never used.
    - Its value is constant but otherwise meaningless, making it effectively useless (e.g. an offset that is always zero, or a boolean flag that is always false, preventing certain logic from executing).
  - If an entire class is marked as unused, it is not necessary to add `@unused` to each of its members.
- Use `@statetable` when a base, or one of its base classes, implements states.
- Use `@paramtable` when a base, or one of its base classes, implements parameters.
  - Use `@paramtablenoinherit` when parameters inherited from a base class conflict with the current base's parameters and must be hidden.
