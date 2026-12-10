---
name: replace-asm-with-c
description: >-
  Replaces hand-written x86 assembly routines (ASM_* in .sx/.s files and their
  asm volatile ("call ASM_...") C wrappers) with native C implementations.
  Use this skill whenever a bug fix, crash fix, or behavior change touches
  hand-written assembly or an ASM_* wrapper function, instead of patching
  asm volatile constraints or editing assembly source files.
---

# Replace ASM with C

When a bug fix or behavior change touches hand-written assembly, implement that behavior in C and stop calling the ASM routine. Do not keep the fix inside `asm volatile` constraints or by editing the `.sx`/`.s` routine.

This applies to `asm volatile ("call ASM_...")` wrappers and the `ASM_*` bodies they call in `src/swars.sx`, `*_s.sx`, or `.s` files. Leave ASM that the change does not need to modify untouched.

## Why

GCC drops stores and return values around `asm volatile ("call ASM_...")` calls because the inline-asm constraints do not describe all registers and memory the routine actually clobbers or uses.

## Steps

1. Identify the C wrapper containing `asm volatile ("call ASM_<name>\n" ...)` and locate `GLOBAL_FUNC(ASM_<name>)` in the assembly sources (e.g., `src/swars.sx` or `*_s.sx`).
2. Inspect the assembly routine to understand its full behavior, inputs (including register-passed arguments from the inline-asm constraints), globals/struct fields touched, side effects, and return value.
3. Disable the old inline-asm call in place by wrapping it in `#if 0 ... #endif` so it remains as a reference.
4. Write the equivalent C implementation — incorporating the required bug fix or behavior change — directly in the C function body.
5. Leave unrelated `ASM_*` wrappers and assembly routines unmodified.
6. Verify the build succeeds and confirm the replaced function no longer executes a live `call ASM_<name>`.

## Examples

```c
/* ❌ BAD — patch the constraint and keep calling ASM */
void person_run_away(struct Thing *p_person)
{
    ulong unused;
    asm volatile ("call ASM_person_run_away\n"
        : "=a" (unused) : "0" (p_person) : "memory");
}

/* ✅ GOOD — C is the live code; the old call stays only as a disabled reference */
void person_run_away(struct Thing *p_person)
{
#if 0
    asm volatile ("call ASM_person_run_away\n"
        : : "a" (p_person));
#endif
    /* equivalent C */
}
```
