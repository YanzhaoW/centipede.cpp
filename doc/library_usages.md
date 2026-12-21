# Library Usage {#library_usage}

[TOC]

## Example

```cpp
#include <centipede/centipede.hpp>
#include <print>

auto main() -> int
{
    constexpr auto num_of_globals = 20;
    auto api = centipede::create({ .n_globals = num_of_globals });

    if(not api)
    {
        std::println("Error: {}", api.error());
        return EXIT_FAILURE;
    }

    constexpr auto n_points = 100;
    const auto entrypoints = get_entry_points(n_points);

    for (const auto& entry_point : entrypoints)
    {
        const auto err = api->add_entrypoint(entry_point);
    }

    const auto is_ok = api->analyze_current_entry();

    api->solve();
    const auto& result = api->get_result();

    std::println("result: {}", result);
}
```

## Main Interface Class

`centipede::API` is the main interface class for the data input and configurations.

### Construction and Configuration

The constructor of the class cannot be called directly, but indirectly via the @ref centipede::create() "centipede::create()" function template:

```cpp
auto api = centipede::create<double,
    { .method = centipede::Method::lms,
      .has_multi_slaves = true,
    }>(
    { .n_globals = num_of_globals });
```

The inputs of this factory function contains both the compile-time configuration `opt` and the runtime as the function argument. The first template parameter specifies the floating point type, which can be either `float` or `double`. The second non-type template parameter has type `centipede::Opt`, which can specify compile-time information, such as the fitting method or whether the multithreading is enabled. The runtime configuration is passed by the function argument with type `centipede::Config`, which can be used to set the runtime information such as the chi square value scaling, the number of global parameters, etc.

This factory function returns a `std::expected<centipede::API, centipede::ErrorCode>` containing either a value of type `centipede::API` on success or an error of type `centipede::ErrorCode` on failure. Therefore, before calling any methods on the return value, one needs to check whether an error occurs during the construction:

```cpp
if(not api)
{
    // handle the error here
}
```

### Entry Point as the Input of API Class

The input data of the API object has `centipede::EntryPoint` type, which is a collection of following data:

- Coefficients of global parameters.
- Coefficients of local parameters.
- A measurement value.

Both the coefficient and the measurement value has `centipede::ValueError` type, containing the value and its corresponding standard deviation (error). It is recommended to have a `EntryPoint` object as a buffer, which is then set from your own input data and passed to the `centipede::API` object:

```cpp
// create an input buffer
auto input_entrypoint = centipede::EntryPoint{};

// Main event loop
for(const auto input : your_input_data())
{
    // Reset the buffer to its initial state
    input_entrypoint.reset();
    // Fill the entrypoint
    input_entrypoint.set_locals(input.locals)
                    .set_globals(input.globals)
                    .set_measurement(input.measurement);

    // Pass the entrypoint to the API object
    api->add_entrypoint(input_entrypoint);
}
```

If the number of global parameter and local parameter coefficients are known during the compile-time, one use the static size version of the `EntryPoint` class:

```cpp
auto input_entrypoint = centipede::EntryPoint<NGlobals, NLoclas>{};
```

For more information about the `EntryPoint` class and its overloaded setter methods, see the class documentation for the @ref centipede::EntryPoint "dynamic size entry point" and @ref centipede::EntryPoint<NLocals, NGlobals> "static size entry point".

### Analyze an Entry

After multiple entry points are passed to the `api` object, the `analyze_current_entry` method must be called to mark the end of the current entry:

```cpp
const auto is_ok = api->analyze_current_entry();
```

This computes the factor matrix as well as the right-hand side (RHS) vector for the current entry, and adds them to the previously accumulated factor matrices and RHS vectors. All entry points added after the call to `analyze_current_entry()` belong to the next entry, until `analyze_current_entry` is called again.

### Compute Updated Parameter

Once all entries are analyzed, updated parameters can be calculated by calling the `solve()` method. It has two overloads. The first takes no argument and the parameter result of `centipede::Result` type can be obtained via a getter:

```cpp
auto is_solve_ok = api->solve();
const auto& result = api->get_result();
```

The second overload takes in an argument of `centipede::Result` type by the non-const reference, which serves as an output:

```cpp
auto result = centipede::Result<double>{};
auto is_solve_ok = api->solve(result);
```
