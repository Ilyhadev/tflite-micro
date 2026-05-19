# Settings for MIK‑32 (RISC‑V, rv32imc_zicsr_zifencei)

TARGET_ARCH := riscv32

export PATH := /mik32_utils/xpack-riscv-none-elf-gcc-14.2.0-3/bin:$(PATH)
TARGET_TOOLCHAIN_PREFIX := riscv-none-elf-

RISCV_ARCH := rv32imc_zicsr_zifencei
RISCV_ABI := ilp32
RISCV_CODE_MODEL := medlow

PLATFORM_FLAGS = \
  -march=$(RISCV_ARCH) \
  -mabi=$(RISCV_ABI) \
  -mcmodel=$(RISCV_CODE_MODEL) \
  -DMIK32V2 \
  -fno-builtin-printf \
  -DTF_LITE_STATIC_MEMORY \
  -DTF_LITE_DISABLE_X86_NEON \
  -fsigned-char \
  -ffunction-sections \
  -fdata-sections \
  -fno-delete-null-pointer-checks \
  -fomit-frame-pointer \
  -g3 -O2

CXXFLAGS += $(PLATFORM_FLAGS) \
  -std=gnu++17 \
  -fabi-version=0 \
  -fno-rtti -fno-exceptions \
  -fno-use-cxa-atexit \
  -fno-threadsafe-statics

CCFLAGS += $(PLATFORM_FLAGS) -std=gnu11

BUILD_TYPE := micro

LDFLAGS += \
  -nostartfiles \
  -Wl,--gc-sections

EXCLUDED_TESTS := tensorflow/lite/micro/mock_micro_graph.cc
# The generic makefile includes eyalroz_printf; we don't need it, but keep it optional.
# Remove if it causes issues.
include $(MAKEFILE_DIR)/ext_libs/eyalroz_printf.inc
