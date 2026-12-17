CC ?= cc
CFLAGS ?= -O3 -std=c11 -Wall -Wextra -Werror
TESTU01_PREFIX ?= /usr/local
BUILD_DIR ?= build
VECTORS ?= ../../../data/prng371_validation/golden_ref_371_warmup2000.txt
CPPFLAGS += -Isrc -I$(TESTU01_PREFIX)/include
LDLIBS += -L$(TESTU01_PREFIX)/lib -ltestu01 -lprobdist -lmylib -lm

.PHONY: all check-vectors clean
all: $(BUILD_DIR)/reference_vectors $(BUILD_DIR)/run_batteries $(BUILD_DIR)/appearance_spacings
$(BUILD_DIR):
	mkdir -p $@
$(BUILD_DIR)/reference_vectors: src/prng371.c src/prng371.h tests/reference_vectors.c | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) src/prng371.c tests/reference_vectors.c -o $@
$(BUILD_DIR)/run_batteries: src/prng371.c src/prng371.h src/run_batteries.c | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) src/prng371.c src/run_batteries.c $(LDFLAGS) $(LDLIBS) -o $@
$(BUILD_DIR)/appearance_spacings: src/prng371.c src/prng371.h src/appearance_spacings.c | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) src/prng371.c src/appearance_spacings.c $(LDFLAGS) $(LDLIBS) -o $@
check-vectors: $(BUILD_DIR)/reference_vectors
	$(BUILD_DIR)/reference_vectors $(VECTORS)
clean:
	rm -f $(BUILD_DIR)/reference_vectors $(BUILD_DIR)/run_batteries $(BUILD_DIR)/appearance_spacings
