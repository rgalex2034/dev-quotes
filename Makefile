BUILD_DIR = build
OUTPUT = $(BUILD_DIR)/dev-quote

build:
	mkdir -p $(BUILD_DIR)
	gcc -lfuse3 -o $(OUTPUT) main.c

clean:
	rm -rf $(BUILD_DIR)

rebuild: clean build
