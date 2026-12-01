.RECIPEPREFIX = >

CC      = gcc
CFLAGS  = -Wall -Wextra -Iinclude -Iexternal/portaudio/include

LDFLAGS = -Lexternal/portaudio/lib -lportaudio -lws2_32

BUILD_DIR   = bin
TARGET      = $(BUILD_DIR)/BestAmp.AudioEngine.exe

TEST_DIR    = test
TEST_TARGET = $(BUILD_DIR)/BestAmpTests.exe
TEST_MAIN   = $(TEST_DIR)/test.c

SRC_DIR     = src
MAIN        = $(SRC_DIR)/main.c

RES_DIR     = res

BA_COMMON   = $(SRC_DIR)/ba_common.c
BA_COMMON_O = $(BUILD_DIR)/ba_common.o
BA_DSP      = $(SRC_DIR)/ba_dsp.c
BA_DSP_O    = $(BUILD_DIR)/ba_dsp.o
BA_AMP      = $(SRC_DIR)/ba_amp.c
BA_AMP_O    = $(BUILD_DIR)/ba_amp.o
BA_PREFS    = $(SRC_DIR)/ba_prefs.c
BA_PREFS_O  = $(BUILD_DIR)/ba_prefs.o
BA_PORTAUDIO_HELPERS    = $(SRC_DIR)/ba_portaudio_helpers.c
BA_PORTAUDIO_HELPERS_O  = $(BUILD_DIR)/ba_portaudio_helpers.o
BA_PORTAUDIO_CB     = $(SRC_DIR)/ba_portaudio_cb.c
BA_PORTAUDIO_CB_O   = $(BUILD_DIR)/ba_portaudio_cb.o
BA_TCP		= $(SRC_DIR)/ba_tcp.c
BA_TCP_O    = $(BUILD_DIR)/ba_tcp.o
BA_TCP_MESSAGES     = $(SRC_DIR)/ba_tcp_messages.c
BA_TCP_MESSAGES_O   = $(BUILD_DIR)/ba_tcp_messages.o

BA_WIN_RES      = $(RES_DIR)/BestAmp.rc
BA_WIN_RES_O    = $(BUILD_DIR)/BestAmp_res.o

STATS           = $(SRC_DIR)/stats.c
STATS_TARGET    = $(BUILD_DIR)/stats.exe

DLL_SRC     = external/portaudio/bin/libportaudio.dll
DLL_DEST    = $(BUILD_DIR)/libportaudio.dll



all: $(TARGET) $(DLL_DEST)

debug: CFLAGS += -g
debug: CFLAGS += -DBA_DEBUG
debug: $(TARGET) $(DLL_DEST)

stats: $(STATS_TARGET) $(DLL_DEST)

test: $(TEST_TARGET) $(DLL_DEST)
> ./$(TEST_TARGET)


$(BUILD_DIR):
> mkdir -p $(BUILD_DIR)


$(BA_WIN_RES_O): $(BA_WIN_RES) | $(BUILD_DIR)
> windres $(BA_WIN_RES) -O coff -o $(BA_WIN_RES_O)

$(BA_COMMON_O): $(BA_COMMON) | $(BUILD_DIR)
> $(CC) $(BA_COMMON) -o $(BA_COMMON_O) -c $(CFLAGS)

$(BA_DSP_O): $(BA_DSP) | $(BUILD_DIR)
> $(CC) $(BA_DSP) -o $(BA_DSP_O) -c $(CFLAGS)

$(BA_AMP_O): $(BA_AMP) | $(BUILD_DIR)
> $(CC) $(BA_AMP) -o $(BA_AMP_O) -c $(CFLAGS)

$(BA_PREFS_O): $(BA_PREFS) | $(BUILD_DIR)
> $(CC) $(BA_PREFS) -o $(BA_PREFS_O) -c $(CFLAGS)

$(BA_PORTAUDIO_HELPERS_O): $(BA_PORTAUDIO_HELPERS) | $(BUILD_DIR)
> $(CC) $(BA_PORTAUDIO_HELPERS) -o $(BA_PORTAUDIO_HELPERS_O) -c $(CFLAGS)

$(BA_PORTAUDIO_CB_O): $(BA_PORTAUDIO_CB) | $(BUILD_DIR)
> $(CC) $(BA_PORTAUDIO_CB) -o $(BA_PORTAUDIO_CB_O) -c $(CFLAGS)

$(BA_TCP_O): $(BA_TCP) | $(BUILD_DIR)
> $(CC) $(BA_TCP) -o $(BA_TCP_O) -c $(CFLAGS)

$(BA_TCP_MESSAGES_O): $(BA_TCP_MESSAGES) | $(BUILD_DIR)
> $(CC) $(BA_TCP_MESSAGES) -o $(BA_TCP_MESSAGES_O) -c $(CFLAGS)


$(TARGET): $(MAIN) \
    $(BA_COMMON_O) \
    $(BA_DSP_O) \
    $(BA_AMP_O) \
    $(BA_PREFS_O) \
    $(BA_PORTAUDIO_HELPERS_O) \
    $(BA_PORTAUDIO_CB_O) \
    $(BA_TCP_O) \
    $(BA_TCP_MESSAGES_O) \
    $(BA_WIN_RES_O) | $(BUILD_DIR)
> $(CC) $(MAIN) $(BUILD_DIR)/*.o -o $@ $(CFLAGS) $(LDFLAGS)

$(TEST_TARGET): $(TEST_MAIN) \
    $(BA_COMMON_O) \
    $(BA_DSP_O) \
    $(BA_AMP_O) \
    $(BA_PREFS_O) \
    $(BA_PORTAUDIO_HELPERS_O) \
    $(BA_PORTAUDIO_CB_O) \
    $(BA_TCP_O) \
    $(BA_TCP_MESSAGES_O) \
    $(BA_WIN_RES_O) | $(BUILD_DIR)
> $(CC) $(TEST_MAIN) $(BUILD_DIR)/*.o -o $@ $(CFLAGS) $(LDFLAGS)

$(STATS_TARGET): $(STATS) \
    $(BA_PORTAUDIO_HELPERS_O) | $(BUILD_DIR)
> $(CC) $(STATS) $(BUILD_DIR)/*.o -o $@ $(CFLAGS) $(LDFLAGS)


$(DLL_DEST): $(DLL_SRC) | $(BUILD_DIR)
> cp $(DLL_SRC) $(DLL_DEST)



clean:
>- rm $(BUILD_DIR)/*.o -I
>- rm $(BUILD_DIR)/*.dll -I
>- rm $(TARGET)

clean-stats:
>- rm $(BUILD_DIR)/stats.exe
