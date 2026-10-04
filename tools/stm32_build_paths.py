"""Keep the STM32 linker map path relative on Windows with Cyrillic project paths."""
import os

Import("env")

map_path = os.path.relpath(
    os.path.join(env.subst("$BUILD_DIR"), env.subst("$PROGNAME") + ".map"),
    env.subst("$PROJECT_DIR"),
).replace("\\", "/")
env.Replace(LINKFLAGS=[
    '-Wl,-Map="%s"' % map_path if str(flag).startswith("-Wl,-Map=") else flag
    for flag in env["LINKFLAGS"]
])
