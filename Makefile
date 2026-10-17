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
_ := $(shell find $(SRC_DIR)/ -type f \( -name '*.c' -o -name '*.cpp' -o -name '*.s' -o -name '*.S' \) | LC_ALL=C sort | sed 's/^src\//SRCS += /' > sources.mk)
endif

DEBUG ?= 0

CXX := clang++
CXXFLAGS := -Wall -Wextra -I$(INCLUDE_DIR) -march=native -mtune=native -flto
ifneq ($(USE_WARNINGS), 1)
CXXFLAGS += -Werror
endif
CXXFLAGS += -std=c++23
LDFLAGS := -flto

ifeq ($(DEBUG), 1)
CXXFLAGS += -g3 -gdwarf-3 -ggdb
endif

include sources.mk

OBJS := $(patsubst %.cpp,%.o,$(SRCS))
SRCS := $(addprefix $(SRC_DIR)/,$(SRCS))
OBJS := $(addprefix $(OBJ_DIR)/,$(OBJS))

LIB_DIR := third-party


.PHONY: all
all:
	@$(MAKE) -j$(shell nproc) $(NAME)

$(NAME): $(OBJS) $(DEPFILES)
	$(CXX) $(LDFLAGS) -o $@ $^

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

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
