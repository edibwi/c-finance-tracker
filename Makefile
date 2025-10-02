# Personal Finance Tracker Makefile

CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -Iinclude
LDFLAGS = -lsqlite3
TARGET = finance_tracker
SRCDIR = src
INCDIR = include
SOURCES = $(wildcard $(SRCDIR)/*.c)
OBJECTS = $(SOURCES:.c=.o)

# Default target
all: $(TARGET)

# Build the main executable with SQLite3 library
$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET) $(LDFLAGS)

# Compile source files to object files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean build files
clean:
	rm -f $(OBJECTS) $(TARGET)

# Install (copy to /usr/local/bin)
install: $(TARGET)
	sudo cp $(TARGET) /usr/local/bin/

# Uninstall
uninstall:
	sudo rm -f /usr/local/bin/$(TARGET)

# Create directories for data
setup:
	mkdir -p data/transactions

# Run the program
run: $(TARGET)
	./$(TARGET)

# Debug build
debug: CFLAGS += -g -DDEBUG
debug: $(TARGET)

# Help
help:
	@echo "Personal Finance Tracker Enhanced - Available targets:"
	@echo "  all      - Build the finance tracker (default)"
	@echo "  clean    - Remove build files"
	@echo "  run      - Build and run the program"
	@echo "  debug    - Build with debug symbols"
	@echo "  setup    - Create necessary directories"
	@echo "  install  - Install to system (requires sudo)"
	@echo "  uninstall- Remove from system (requires sudo)"
	@echo "  help     - Show this help message"
	@echo ""
	@echo "Requirements:"
	@echo "  - SQLite3 development library (libsqlite3-dev)"
	@echo "  - GCC compiler with C99 support"
	@echo ""
	@echo "New Features:"
	@echo "  ✓ Enhanced input with auto-complete and history"
	@echo "  ✓ Advanced search and filtering capabilities"
	@echo "  ✓ Transaction pagination and sorting"
	@echo "  ✓ Undo/Redo functionality"
	@echo "  ✓ CSV import/export with validation"
	@echo "  ✓ SQLite database with better performance"

.PHONY: all clean install uninstall setup run debug help
