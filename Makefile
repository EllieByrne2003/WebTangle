export OBJ_DEST = $(shell pwd)/obj

SOURCES := $(shell find $(OBJ_DEST) -name '*.o')
# target macros

TARGET_STATIC := out/libwt.a
TARGET_DYNAMIC := out/libwt.so

# compile macros
DIRS := src # FILL: only the dirs which contain the src files, in this case, `src` should be added
OBJS :=  # FILL: only the objects in current dir, and do not include the one contains `main()`

# intermedia compile macros
# NOTE: ALL_OBJS are intentionally left blank, no need to fill it
ALL_OBJS := $(OBJS)
CLEAN_FILES := $(TARGET_STATIC) $(TARGET_DYNAMIC) $(OBJS)
DIST_CLEAN_FILES := $(OBJS)

# recursive wildcard
rwildcard=$(foreach d,$(wildcard $(addsuffix *,$(1))),$(call rwildcard,$(d)/,$(2))$(filter $(subst *,%,$(2)),$(d)))

# default target
default: show-info all

# non-phony targets
$(TARGET_STATIC): build-subdirs $(OBJS) find-all-objs 
	@echo -e "\t" AR rcs $@ $(SOURCES)
	@$(AR) rcs $@ $(SOURCES)

$(TARGET_DYNAMIC): build-subdirs $(OBJS) find-all-objs 
	@echo -e "\t" CXX -shared $(CXXFLAGS) $(SOURCES) -o $@
	@$(CXX) -shared -o $@ $(SOURCES) $(CXXFLAGS) -fPIC

# phony targets
.PHONY: all
all: $(TARGET_STATIC) $(TARGET_DYNAMIC)
	@echo Libraries built: $(TARGET_STATIC) $(TARGET_DYNAMIC)

.PHONY: static
static: $(TARGET_STATIC)
	@echo Static library built: $<

.PHONY: dynamic
dynamic: $(TARGET_DYNAMIC)
	@echo Dynamic library built: $<

.PHONY: clean
clean: clean-subdirs
	@echo CLEAN $(CLEAN_FILES)
	@rm -f $(CLEAN_FILES)

.PHONY: distclean
distclean: clean-subdirs
	@echo CLEAN $(DIST_CLEAN_FILES)
	@rm -f $(DIST_CLEAN_FILES)

# phony funcs
.PHONY: find-all-objs
find-all-objs:
	$(eval ALL_OBJS += $(call rwildcard,$(DIRS),*.o))

.PHONY: show-info
show-info:
	@echo Building Project

# need to be placed at the end of the file
mkfile_path := $(abspath $(lastword $(MAKEFILE_LIST)))
export PROJECT_PATH := $(patsubst %/,%,$(dir $(mkfile_path)))
export MAKE_INCLUDE=$(PROJECT_PATH)/config/make.global
export SUB_MAKE_INCLUDE=$(PROJECT_PATH)/config/submake.global
include $(MAKE_INCLUDE)

# # Compiler and flags
# CC = gcc
# CFLAGS = -Wall -g

# # Source and object directories
# SRC_DIR = src
# OBJ_DIR = obj

# # Find all .c files in src directory, including subdirectories
# SRCS = $(shell find $(SRC_DIR) -name '*.c')

# # Generate object files with the same directory structure in obj
# OBJS = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS))

# # Output executable name
# TARGET = program

# # Static library file
# STATIC_LIB = libwt.a

# # Default target
# # all: $(TARGET)
# all: $(STATIC_LIB)

# $(STATIC_LIB) : $(OBJS)
# 	mkdir out
# 	ar rcs out/$@ $(OBJS)

# # # Rule for linking the final executable
# # $(TARGET): $(OBJS)
# # 	$(CC) $(CFLAGS) -o $@ $(OBJS)

# # Rule to compile each .c file into an .o file (create nested directories if needed)
# $(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
# 	@mkdir -p $(dir $@)  # Ensure the directory exists
# 	$(CC) $(CFLAGS) -c $< -o $@

# # Clean up object files and the executable
# clean:
# 	rm -rf $(OBJ_DIR) $(TARGET)

# # Phony targets
# .PHONY: all clean