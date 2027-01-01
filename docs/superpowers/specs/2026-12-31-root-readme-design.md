# Catalog-First Root README Design

## Intent
Create a root `README.md` that helps embedded C developers discover, evaluate, and integrate modules in this repository.

## Goals
- Present the library as a collection of reusable, hardware-independent embedded C modules.
- Catalog each module directory and explain its purpose.
- Explain the repository's integration model and tick/callback conventions.
- Link to the existing button module README.
- Keep instructions accurate: there is no build system or platform example in the repository.

## Non-goals
- Re-document every public function.
- Add platform-specific setup, build scripts, or dependencies.
- Rewrite module code or add module examples beyond concise integration guidance.

## Constraints
- Use Markdown and existing repository terminology.
- Link only to files present in the repository.
- State C99-or-later support only where supported by the existing headers.
- License the README under the repository's Apache License 2.0 context.

## Approaches
1. **Catalog-first README**: lead with module discovery and keep integration guidance compact. Recommended because the repository is a set of independent modules with no build system.
2. Getting-started README: lead with setup and one firmware example. Rejected because setup varies by MCU and no canonical build system is provided.
3. Contributor README: lead with architecture and conventions. Rejected because it does not optimize for developers finding a module.

The approved approach is catalog-first.

## Proposed Structure
1. Project name and one-sentence description.
2. Module table with directory, purpose, and integration requirements.
3. Common integration guidance for copying headers and sources into a firmware project.
4. Timing and hardware-adaptation conventions.
5. A short module usage example only if it can remain platform-neutral.
6. License section.

## Builder Calls
- Module descriptions will come from the public headers and implementations.
- Missing README or build metadata will be described plainly rather than inferred.
- "C99+" will be used as a general requirement only if the module headers demonstrate it.
