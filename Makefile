# SPDX-License-Identifier: CC0-1.0
#
# SPDX-FileContributor: Antonio Niño Díaz, 2023-2024

LIBS	= -lnds9d
CFLAGS	= -g
CPPFLAGS	= -g

BLOCKSDS	?= /opt/blocksds/core

# User config

NAME		:= fenworld-ds
GAME_TITLE	:= Fenworld DS
GAME_SUBTITLE	:= the thing but now on ds

GFXDIRS	:= graphics
DEFINES := -DNO_CLION_INCLUDES

include Makefile_base
