# This file was generated using ft-templates
# https://github.com/seekrs/ft-templates

NAME := Gomoku
MAKE := make --no-print-directory --debug=none
-include development.mk

SRC_DIR := src
INCLUDE_DIR := include
BUILD_DIR := build
OBJ_DIR := $(BUILD_DIR)/obj

ifeq ($(DEVELOPMENT), 1)
DEBUG := 1
USE_WARNINGS := 1
_ := $(shell find $(SRC_DIR)/ -type f -name '*.cpp' | LC_ALL=C sort | sed 's/^src\//SRCS += /' > sources.mk)
endif

DEBUG ?= 0

THIRD_PARTY_DIR := third-party
RAYLIB_DIR := $(THIRD_PARTY_DIR)/raylib/src
RAYLIB_LIB := $(RAYLIB_DIR)/libraylib.a
RAYGUI_DIR := $(THIRD_PARTY_DIR)/raygui/src
RAYLIB_CPP_DIR  := $(THIRD_PARTY_DIR)/raylib-cpp
AUTONIXGL_DIR  := $(THIRD_PARTY_DIR)/autonixgl

CC := clang
CXX := clang++
CXXFLAGS := -Wall -Wextra -I$(INCLUDE_DIR) -march=native -mtune=native -O2 -flto -MMD -MP
ifneq ($(USE_WARNINGS), 1)
CXXFLAGS += -Werror
endif
CXXFLAGS += -std=c++23
CXXFLAGS += -I$(RAYLIB_DIR) -isystem$(RAYGUI_DIR) -I$(THIRD_PARTY_DIR) -I$(RAYLIB_CPP_DIR)/include -I$(AUTONIXGL_DIR)
LDFLAGS := -flto $(RAYLIB_LIB) -lX11

ifeq ($(DEBUG), 1)
CXXFLAGS += -g3 -gdwarf-3 -ggdb
NASMFLAGS += -g
endif

include sources.mk

OBJS := $(patsubst %.cpp,%.o,$(SRCS))
SRCS := $(addprefix $(SRC_DIR)/,$(SRCS))
OBJS := $(addprefix $(OBJ_DIR)/,$(OBJS))

.PHONY: all
all:
	@$(MAKE) -j$(shell nproc) $(NAME)

$(NAME): $(OBJS) $(RAYLIB_LIB)
	$(CXX) $(LDFLAGS) -o $@ $^

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(RAYLIB_LIB): $(RAYLIB_DIR)
	$(MAKE) --no-print-directory -C $(RAYLIB_DIR) CC=$(CC)

.PHONY: fclean
oclean:
	rm -rf $(BUILD_DIR)

.PHONY: remake
remake: oclean all

.PHONY: clean
clean: oclean

.PHONY: fclean
fclean: oclean
	rm -rf $(NAME)

.PHONY: compile_commands.json
compile_commands.json: oclean
	bear -- $(MAKE) USE_WARNINGS=1 $(OBJS) 

.PHONY: re
re: fclean
	@$(MAKE) -j$(shell nproc) $(NAME)

-include $(OBJS:.o=.d)