PROJECT_NAME = hack_me

CC = clang
CFLAGS = -std=c11 -Werror -Wall -Wextra -pedantic-errors -Wconversion -Wsign-conversion
LDFLAGS= -lm -lcrypto -lc
FILE_TYPE = c

SOURCEDIR = ./src
BUILDDIR = ./build
EXECUTABLE = $(PROJECT_NAME)
SOURCES = $(wildcard $(SOURCEDIR)/*.$(FILE_TYPE)) \
                                        $(wildcard $(SOURCEDIR)/*/*.$(FILE_TYPE))
OBJECTS = $(patsubst $(SOURCEDIR)/%.$(FILE_TYPE),$(BUILDDIR)/%.o,$(SOURCES))

# Colors
GREEN = \e[32m
NC = \e[0m

MSG_RUN = "$(GREEN)======== Running program - $(PROJECT_NAME) ========$(NC)"

.PHONY: all
all: build

.PHONY: build
build: pre-build $(BUILDDIR)/$(EXECUTABLE)

.PHONY: pre-build
pre-build:
	@if [ ! -e $(BUILDDIR) ]; then mkdir -p $(BUILDDIR); fi

.PHONY: rebuild
rebuild: clean build

.PHONY: run 
run: build
	@echo -e $(MSG_RUN)
	$(BUILDDIR)/$(EXECUTABLE)

$(BUILDDIR)/$(EXECUTABLE): $(OBJECTS)
	$(CC) $^ -o $@ $(LDFLAGS)

$(OBJECTS): $(BUILDDIR)/%.o : $(SOURCEDIR)/%.$(FILE_TYPE)
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: clean
clean:
	rm -rf $(BUILDDIR)
