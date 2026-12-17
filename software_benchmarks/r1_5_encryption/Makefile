CC = gcc
CFLAGS = -O2 -Wall -Wextra
BUILD ?= build
.PHONY: all verify clean
all: $(BUILD)/benchmark $(BUILD)/check_benchmark $(BUILD)/libcooja.so
$(BUILD):
	mkdir -p $@
$(BUILD)/prng371.o: src/prng371.c src/prng371.h | $(BUILD)
	$(CC) $(CFLAGS) -Isrc -c $< -o $@
$(BUILD)/benchmark.o: src/benchmark.c inputs/image_data.h | $(BUILD)
	$(CC) $(CFLAGS) -Isrc -Iinputs -c $< -o $@
$(BUILD)/benchmark: $(BUILD)/benchmark.o $(BUILD)/prng371.o
	$(CC) $(CFLAGS) $^ -o $@
$(BUILD)/check_benchmark.o: src/check_benchmark.c src/benchmark.c inputs/image_data.h | $(BUILD)
	$(CC) $(CFLAGS) -Isrc -Iinputs -c $< -o $@
$(BUILD)/check_benchmark: $(BUILD)/check_benchmark.o $(BUILD)/prng371.o
	$(CC) $(CFLAGS) $^ -o $@
$(BUILD)/libcooja.so: src/prng371.c src/prng371.h | $(BUILD)
	$(CC) $(CFLAGS) -fPIC -shared -Isrc $< -o $@
verify: all
	python3 verify.py --build-dir $(BUILD)
clean:
	rm -rf $(BUILD)
