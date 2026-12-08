BUILD_DIR = build
OUTPUT = $(BUILD_DIR)/dev-quote

build:
	mkdir -p $(BUILD_DIR)
	gcc -o $(OUTPUT) main.c -lfuse3

clean:
	rm -rf $(BUILD_DIR)

rebuild: clean build
