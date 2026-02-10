CC = cl.exe
CFLAGS = /Wall /WX /nologo /Itinky /wd4668 /wd4820 /wd4255 /wd4710 /wd4711 /wd5045

BUILD_DIR = build
TINKY_BUILD_DIR = $(BUILD_DIR)\tinky
WINKEY_BUILD_DIR = $(BUILD_DIR)\winkey

TINKY = svc.exe
TINKY_SRC_DIR = tinky
TINKY_SRCS =	$(TINKY_SRC_DIR)\main.c		\
				$(TINKY_SRC_DIR)\service.c	\
				$(TINKY_SRC_DIR)\control.c

TINKY_OBJS = $(TINKY_SRCS:.c=.obj)
TINKY_OBJS = $(TINKY_OBJS:tinky\=build\tinky\\)

WINKEY = winkey.exe
WINKEY_SRC_DIR = winkey
WINKEY_SRCS =	$(WINKEY_SRC_DIR)\main.c			\
				$(WINKEY_SRC_DIR)\keyboard_hook.c	\
				$(WINKEY_SRC_DIR)\key_name.c		\
				$(WINKEY_SRC_DIR)\log_file.c

WINKEY_OBJS = $(WINKEY_SRCS:.c=.obj)
WINKEY_OBJS = $(WINKEY_OBJS:winkey\=build\winkey\\)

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

.PHONY: all clean re
