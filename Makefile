CC = cl.exe
CFLAGS = /Wall /WX /nologo /Itinky /wd4668 /wd4820 /wd4255 /wd4710 /wd4711 /wd5045

BUILD_DIR = build
TINKY_BUILD_DIR = $(BUILD_DIR)\tinky
WINKEY_BUILD_DIR = $(BUILD_DIR)\winkey

TINKY = svc.exe
TINKY_SRC_DIR = tinky
TINKY_SRCS = $(TINKY_SRC_DIR)\main.c $(TINKY_SRC_DIR)\service.c $(TINKY_SRC_DIR)\control.c
TINKY_OBJS = $(TINKY_BUILD_DIR)\main.obj $(TINKY_BUILD_DIR)\service.obj $(TINKY_BUILD_DIR)\control.obj

WINKEY = winkey.exe
WINKEY_SRC_DIR = winkey
WINKEY_SRCS = $(WINKEY_SRC_DIR)\main.c
WINKEY_OBJS = $(WINKEY_BUILD_DIR)\main.obj

all: $(BUILD_DIR) $(TINKY) $(WINKEY)

$(BUILD_DIR):
	@if not exist $(BUILD_DIR) mkdir $(BUILD_DIR)
	@if not exist $(TINKY_BUILD_DIR) mkdir $(TINKY_BUILD_DIR)
	@if not exist $(WINKEY_BUILD_DIR) mkdir $(WINKEY_BUILD_DIR)

$(TINKY): $(TINKY_OBJS)
	@echo Linking $(TINKY)
	@$(CC) /nologo /Fe$(TINKY) $(TINKY_OBJS) advapi32.lib

$(WINKEY): $(WINKEY_OBJS)
	@echo Linking $(WINKEY)
	@$(CC) /nologo /Fe$(WINKEY) $(WINKEY_OBJS) user32.lib

{$(TINKY_SRC_DIR)}.c{$(TINKY_BUILD_DIR)}.obj:
	@powershell -Command "Write-Host -NoNewline 'Compiling $< ... '"
	@$(CC) $(CFLAGS) /c $< /Fo$@ >nul && echo OK || echo FAILED

{$(WINKEY_SRC_DIR)}.c{$(WINKEY_BUILD_DIR)}.obj:
	@powershell -Command "Write-Host -NoNewline 'Compiling $< ... '"
	@$(CC) $(CFLAGS) /c $< /Fo$@

clean:
	@if exist $(BUILD_DIR) rd /S /Q $(BUILD_DIR)
	@if exist $(TINKY) del /Q $(TINKY)
	@if exist $(WINKEY) del /Q $(WINKEY)

re: clean all

help:
	@echo Tinkey Winkey Build:
	@echo   all     - Build both projects (default)
	@echo   winkey  - Build only winkey.exe
	@echo   clean   - Remove build artifacts
	@echo   re      - Clean and rebuild
	@echo   help    - Show this help message
