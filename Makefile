.PHONY: about
about:
	@echo "This Makefile is a simple wrapper around idf.py for ESP-IDF"
	@echo "Available targets:"
	@egrep -v "^\t" Makefile | grep -v ".PHONY" | egrep -v '^\s*$$' | sed 's/^\(.*\):.*/  \1/'

.PHONY: esp-docs
esp-docs:
	idf.py docs

.PHONY: all
all: configure build flash

.PHONY: configure
configure:
	idf.py set-target esp32c6

.PHONY: build
build:
	idf.py build

.PHONY: flash
flash:
	idf.py flash

.PHONY: erase
erase:
	idf.py erase-flash

.PHONY: monitor
monitor:
	idf.py monitor

.PHONY: kill-monitor
kill-monitor:
	pkill -f "idf.py monitor"

.PHONY: clean
clean:
	idf.py fullclean
	rm -rf build
	rm -f sdkconfig*
