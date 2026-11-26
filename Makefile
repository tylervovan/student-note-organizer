.DEFAULT_GOAL := help

BUILD_DIR ?= build/make

ifneq ($(MSYSTEM),) # windows
EXE_SUFFIX := .exe
endif

ORGANIZER_SOURCE := src/NoteOrganizer.cpp
ORGANIZER_HEADER := src/NoteOrganizer.h
APP := $(BUILD_DIR)/student-note-organizer$(EXE_SUFFIX)

.PHONY: help all run clean

help:
	@printf '%s\n' \
	    'make help   Show this help (default)' \
	    'make all    Build the organizer' \
	    'make run    Build and start the organizer' \
	    'make clean  Remove the Make-built executable'

all: $(APP)

run: $(APP)
	"$(APP)"

clean:
	$(RM) "$(APP)"

$(APP): src/main.cpp $(ORGANIZER_SOURCE) $(ORGANIZER_HEADER) | $(BUILD_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++17 $< $(ORGANIZER_SOURCE) $(LDFLAGS) $(LDLIBS) -o $@

$(BUILD_DIR):
	mkdir -p $@
