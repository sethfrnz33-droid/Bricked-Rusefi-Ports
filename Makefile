CXX ?= g++
TC_PREFIX ?= tricore-elf-
PORT := firmware/hw_layer/ports/tricore/bringup/cp14
OUT := .build/host
.PHONY: all list test bringup clean
all: list
list:
	@printf '%s\n' 'EDC17CP14 Brick: TC1796 bring-up only' 'MSD80 Brick: planned' 'MSD81 Brick: planned' 'No flashable TC17 firmware build yet'
test:
	@mkdir -p $(OUT)
	@set -e; for n in reference csa_layout stm_timebase adc_frame; do $(CXX) -std=c++17 -Wall -Wextra -Werror -pedantic -O2 $(PORT)/test_$$n.cpp -o $(OUT)/test_$$n; $(OUT)/test_$$n; done
bringup:
	TC_PREFIX="$(TC_PREFIX)" bash $(PORT)/build_native.sh
clean:
	rm -rf $(OUT) $(PORT)/build-native
