.PHONY: all clean

#工作目录
ROOT_DIR := .
COMPILE_TOOLS_DIR := compile_tools
OUTPUT := out
BUILD_DIR := $(ROOT_DIR)/$(OUTPUT)/build

IMAGES_DIR := $(OUTPUT)/images

SRC_FILE := 
OPTIONAL_LIBS :=

FIRMWARE_NAME=$(OUTPUT)/um_lte_cat1_oc.fwpkg

BIN_NAME := application_cat1
ELF_FILE := $(IMAGES_DIR)/$(BIN_NAME).elf
BIN_FILE := $(IMAGES_DIR)/$(BIN_NAME).bin
SIGN_CONFIG := prebuild/application-cat1/config/application_cat1.cfg
# add C file
SRC_FILE+=$(wildcard src/*.c) \
		  $(wildcard example/src/*.c) \
		  $(wildcard open_tools/cJSON/*.c)

# add header file path
INC_DIRS+=-I./inc \
		  -I./inc/common_headers \
		  -I./inc/lwip \
		  -I./inc/lwip/fuzz \
		  -I./inc/lwip/unit \
		  -I./inc/lwip_adapter \
		  -I./inc/musl/arch/riscv32 \
		  -I./inc/musl/arch/generic \
		  -I./inc/musl \
		  -I./inc/Huawei_LiteOS/arch/riscv/include \
		  -I./inc/Huawei_LiteOS/kernel/include \
		  -I./inc/Huawei_LiteOS/targets/cat1/include \
		  -I./inc/Huawei_LiteOS/drivers/interrupt/include \
		  -I./inc/Huawei_LiteOS/drivers/timer/include \
		  -I./inc/network \
		  -I./inc/os/cmsis \
		  -I./inc/umapi \
		  -I./inc/mbedtls \
		  -I./example/inc \
		  -I./inc/umapi/um_gnss \
		  -I./open_tools/cJSON \
		  -I./inc/umapi/um_sms \
		  -I./prebuild/common/board/memory_config/include \
		  -I./prebuild/common/board/memory_config/include/product

OPTIONAL_LIBS+=


OBJS := $(addprefix $(BUILD_DIR)/, $(patsubst %.c, %.o, $(SRC_FILE)))

CFLAGS+= -std=c11 -Wall -Werror -Wextra -Winit-self -Wpointer-arith -Wstrict-prototypes -fno-strict-aliasing -Os -fno-unwind-tables --target=riscv32 -march=rv32imcxlinxma_xlinxmb_xlinxmc -mabi=ilp32 -ffunction-sections -fdata-sections -fno-common -fsigned-char -fstack-protector-strong -mllvm -allow-unalign-ldst=false -Wno-unused-command-line-argument -fuse-ld -mllvm -enable-lwgp=true -g -fshort-enums -MMD -MP

include prebuild/application-cat1/config/um_define_flag.mk
CFLAGS+=$(DEFINES)
# 设置编译器标志
SUPPORT_APP_PROGRAM_A_FLAG := $(findstring -DSUPPORT_APP_PROGRAM_A,$(DEFINES))
LINK_FLAGS = -ug_fsmap -ulittlefs_fsmap -ug_fsmap_end -Wl,--gc-sections -nostdlib -static -Wl,--gc-sections,--cref,-M --target=riscv32 -Wl, -T$(IMAGES_DIR)/linker.lds -nostartfiles -Wl,-Map=$(IMAGES_DIR)/$(BIN_NAME).map -Wl,--print-memory-usage -fuse-ld -Wl,--relax-gp -Wl, -L$(COMPILE_TOOLS_DIR)/linx-llvm-binary-release-win-musl/riscv32-elf/lib/rv32imcxlinxma_xlinxmb_xlinxmc_xlinxmd_ilp32


include prebuild/application-cat1/config/um_lib_link_flag.mk


#编译工具链
PATH := $(COMPILE_TOOLS_DIR)\MinGW\bin;$(COMPILE_TOOLS_DIR)\linx-llvm-binary-release-win-musl\bin;$(COMPILE_TOOLS_DIR)\python;$(COMPILE_TOOLS_DIR)\utils;$(PATH)

CC :=      clang.exe
LD :=      riscv32-linux-musl-ld.exe
AR :=      riscv32-linux-musl-ar.exe
OBJCOPY := riscv32-linux-musl-objcopy.exe
OBJDUMP := riscv32-linux-musl-objdump.exe
NM :=      riscv32-linux-musl-nm.exe
MKDIR :=   mkdir.exe
DATE :=    date.exe
RM :=      rm.exe
CP :=      cp.exe
PYTHON :=  python.exe
SIGN_TOOL := sign_tool_pltuni.exe

DEP :=$(OBJS:.o=.d)
-include $(DEP)

ifneq ($(SUPPORT_APP_PROGRAM_A_FLAG),)
include customer_app/customer_app.mk
all:app customer_app firmware
else
all:app firmware
endif

LINK_INC_DIR =-I./prebuild/common/board/memory_config/include \
			  -I./prebuild/common/board/memory_config/include/product \
			  -I./inc \
			  -I./inc/common_headers

link_file: $(IMAGES_DIR)
	$(CC) -P -xc -E -o $(IMAGES_DIR)/linker.lds $(LINK_INC_DIR) $(CFLAGS) -DROM_MAP=prebuild/common/board/linker/app_core/rom_map.prelds prebuild/common/board/linker/app_core/linker.prelds

# 确保输出目录存在
$(IMAGES_DIR):
	@$(MKDIR) -p $@

# 主应用构建目标（生成 ELF 与主 bin）
app: $(IMAGES_DIR) $(ELF_FILE) $(BIN_FILE)
	@echo "done building app targets."

# 链接生成 ELF 文件
# 如果定义了 SUPPORT_APP_PROGRAM_A，需要先创建 customer_app 静态库
ifneq ($(SUPPORT_APP_PROGRAM_A_FLAG),)
$(ELF_FILE): $(IMAGES_DIR) $(OBJS) $(CUSTOMER_APP_LIB) link_file
else
$(ELF_FILE): $(IMAGES_DIR) $(OBJS) link_file
endif
	@$(RM) -rf $(wildcard $(OUTPUT)/*.fwpkg*)
	@echo "Linking $@ ..."
	$(CC) -o $@ $(LINK_FLAGS) -g $(OBJS)  -Llibs\application-cat1 -Lsrc -L$(BUILD_DIR) -Wl,--start-group -Wl,--enjal8m  $(OPTIONAL_LIBS) $(LINK_LIBRARIES)

# 生成主 BIN 文件（去掉 customer_app 分区段）
# 注意：如果存在 customer_app，主 bin 不会立即签名，而是在合并后统一签名
$(BIN_FILE): $(ELF_FILE)
	@echo "Generating $@ ..."
	$(OBJCOPY) --gap-fill 0xFF -O binary -R .fls_loader_ram -R .logstr -R .ARM -R .ARM -R .customer_app_text -R .customer_app_data $< $@
	$(OBJDUMP) -x -S -l $< > $(IMAGES_DIR)/$(BIN_NAME).lst
	$(NM) -S -n --format=sysv $< > $(IMAGES_DIR)/$(BIN_NAME).nm
	$(OBJDUMP) -d -m riscv $< > $(IMAGES_DIR)/$(BIN_NAME).asm
	$(PYTHON) tools/script/elftodu.py ./ $< $(NM) > $(IMAGES_DIR)/$(BIN_NAME).du
	$(PYTHON) tools/script/mem_stats.py $(IMAGES_DIR)/$(BIN_NAME).lst $(IMAGES_DIR)/$(BIN_NAME).du $(IMAGES_DIR)/linker.lds cat1 > $(IMAGES_DIR)/$(BIN_NAME).mem
	$(PYTHON) tools/script/get_lfs_memconfig.py inc/um_oc_fs_size.h $(SIGN_CONFIG) 0 $(IMAGES_DIR)/$(BIN_NAME).lst $(CC) $(CFLAGS) $(INC_DIRS)
	@echo "[FS CONFIG] LFS_SIZE=$(LFS_SIZE), UM_APP_PROGRAM_A_LENGTH=$(UM_APP_PROGRAM_A_LENGTH)"
	@echo "Note: Signing will be done after merge if customer_app exists"

# 定义中间文件路径（用于合并、签名、分割流程）
APP_BIN := $(IMAGES_DIR)/$(BIN_NAME).bin
CUSTOMER_APP_BIN := $(CUSTOMER_APP_BIN_FILE)
APP_SIGNED := $(IMAGES_DIR)/application_sign.bin
TEST_KEY_BIN := $(IMAGES_DIR)/application_cat1_key.bin
TEST_APP_CODE_BIN := $(IMAGES_DIR)/application_cat1_code.bin
# 为了与完整 SDK 一致，并避免在 fwpkg 中出现两个 customer_app 文件，这里直接复用 application_cat1_customer_app.bin 作为最终文件名
CUSTOMER_APP_FINAL := $(IMAGES_DIR)/application_cat1_customer_app.bin
MODIFY_BIN_FILE := tools/script/modify_bin_file.py
UPDATE_SIGN_CONFIG := tools/script/update_sign_config.py

# 从头文件自动生成 Make 变量文件，避免手工同步
FS_SIZE_SCRIPT := $(abspath tools/script/get_fs_size_makevars.py)
FS_SIZE_HEADER := $(abspath inc/um_oc_fs_size.h)
FS_SIZE_VARS_MK := $(IMAGES_DIR)/fs_size_vars.mk
# 确保输出目录存在（避免脚本写文件失败）
$(shell $(MKDIR) -p $(IMAGES_DIR))
# 编译开始时打印一次来源头文件，便于定位配置来源
$(info Generating fs size vars from $(FS_SIZE_HEADER) ...)
# 通过当前编译器和编译选项进行预处理，确保宏取值与实际编译分支一致
FS_VARS_GEN_RESULT := $(shell $(PYTHON) $(FS_SIZE_SCRIPT) $(FS_SIZE_HEADER) $(FS_SIZE_VARS_MK) $(CC) $(CFLAGS) $(INC_DIRS) && echo OK)
ifeq ($(strip $(FS_VARS_GEN_RESULT)),OK)
# 仅在生成成功时包含变量文件，后续可直接使用 LFS_SIZE / UM_APP_PROGRAM_A_LENGTH
include $(FS_SIZE_VARS_MK)
else
$(error Failed to generate $(FS_SIZE_VARS_MK). Please check $(FS_SIZE_SCRIPT) and macros in $(FS_SIZE_HEADER))
endif


# 控制是否跳过合并、签名、分割流程
# 如果设置了 SKIP_MERGE_SIGN_SPLIT=1，则只签名 app，不执行 merge/split
# 如果设置了 SKIP_MERGE_SIGN_SPLIT=0，则执行完整的 merge/sign/split 流程
#Full upgrade does not require merging, signing, or splitting
UM_BUILD_MODE_NO_SPLIT ?= 0

APP_PROGRAM_FULL_LENHGTH = 0x162000
A_CORE_PART_AND_SIGN_KEY_SIZE = 0x1000
APP_BURN_ADDR := 0x489000
#Partition size of burning A core without customer_app
APP_BURN_SIZE_NO_SPLIT_WITHOUT_CUSTOMER := $(APP_PROGRAM_FULL_LENHGTH)
# Layout for NO_SPLIT mode (UM_BUILD_MODE_NO_SPLIT=1)
#The burning size of the app partition when UM_SULLD_MODED_SPLIT=1
#0x162000-lfs_size-custom_app_size
APP_BURN_SIZE_NO_SPLIT_WITH_CUSTOMER := $(shell $(PYTHON) -c "print(hex($(APP_PROGRAM_FULL_LENHGTH)-$(LFS_SIZE)-$(UM_APP_PROGRAM_A_LENGTH)))")
#The burning size of the app partition when UM_SULLD_MODED_SPLIT=0
# 0x162000-0x1000-custom_app_size-lfs_size
TEST_APP_CODE_SIZE := $(shell $(PYTHON) -c "print(hex($(APP_PROGRAM_FULL_LENHGTH)-$(A_CORE_PART_AND_SIGN_KEY_SIZE)-$(LFS_SIZE)-$(UM_APP_PROGRAM_A_LENGTH)))")
#Starting burning address of customer partition
# 0x48A000 + TEST_APP_CODE_SIZE
CUSTOMER_APP_BURN_ADDR := $(shell $(PYTHON) -c "print(hex($(APP_BURN_ADDR)+$(A_CORE_PART_AND_SIGN_KEY_SIZE)+$(TEST_APP_CODE_SIZE)))")
#0x162000-0x1000-TEST_APP_CODE_SIZE
CUSTOMER_APP_BURN_SIZE := $(shell $(PYTHON) -c "print(hex($(APP_PROGRAM_FULL_LENHGTH)-$(A_CORE_PART_AND_SIGN_KEY_SIZE)-$(TEST_APP_CODE_SIZE)))")
# 0x162000-0x1000-custom_app_size-lfs_size + 0xD00
APP_COMPLETE_SIZE := $(shell $(PYTHON) -c "print(hex($(APP_PROGRAM_FULL_LENHGTH)-$(A_CORE_PART_AND_SIGN_KEY_SIZE)-$(LFS_SIZE)-$(UM_APP_PROGRAM_A_LENGTH)+0xD00))")
TEST_KEY_BURN_ADDR := $(APP_BURN_ADDR)
TEST_APP_CODE_BURN_ADDR := $(shell $(PYTHON) -c "print(hex($(TEST_KEY_BURN_ADDR)+$(A_CORE_PART_AND_SIGN_KEY_SIZE)))")

SIGN_CONFIG_TMP := $(IMAGES_DIR)/application_cat1_sign.cfg
$(SIGN_CONFIG_TMP): $(SIGN_CONFIG)
	@echo "Creating temporary sign config..."
	@$(MKDIR) -p $(IMAGES_DIR)
	@$(CP) $(SIGN_CONFIG) $(SIGN_CONFIG_TMP)
	@echo "Updating SrcFile and DstFile paths in sign config..."
	@$(PYTHON) $(UPDATE_SIGN_CONFIG) $(SIGN_CONFIG_TMP) $(APP_BIN) $(APP_SIGNED)

# Main logic based on build mode and customer_app presence
ifeq ($(UM_BUILD_MODE_NO_SPLIT), 1)
    # --- NO-SPLIT MODE --- (Sign only, no merge/split)
    ifneq ($(SUPPORT_APP_PROGRAM_A_FLAG),)
        CUSTOMER_APP_FINAL := $(CUSTOMER_APP_BIN)
    endif

    $(APP_SIGNED): $(BIN_FILE) $(SIGN_CONFIG_TMP)
	@echo "[Build Mode] NO_SPLIT enabled. Signing only."
	$(SIGN_TOOL) 0 $(SIGN_CONFIG_TMP)
else
    # --- SPLIT MODE (default) ---
    ifneq ($(SUPPORT_APP_PROGRAM_A_FLAG),)
        # With customer_app: full merge, sign, split process
        $(APP_SIGNED): $(BIN_FILE) $(CUSTOMER_APP_BIN_FILE) $(SIGN_CONFIG_TMP)
	    @echo "[Build Mode] SPLIT (default). Full merge-sign-split process."
	    $(PYTHON) $(MODIFY_BIN_FILE) complete $(APP_BIN) $(APP_COMPLETE_SIZE)
	    $(PYTHON) $(MODIFY_BIN_FILE) complete $(CUSTOMER_APP_BIN) 0x30
	    $(PYTHON) $(MODIFY_BIN_FILE) merge $(APP_BIN) $(APP_BIN) $(CUSTOMER_APP_BIN)
	    $(SIGN_TOOL) 0 $(SIGN_CONFIG_TMP)
	    $(PYTHON) $(MODIFY_BIN_FILE) split $(APP_SIGNED) "$(TEST_KEY_BIN)|$(A_CORE_PART_AND_SIGN_KEY_SIZE)" "$(TEST_APP_CODE_BIN)|$(TEST_APP_CODE_SIZE)" "$(CUSTOMER_APP_FINAL)|0"
    else
        # Without customer_app: sign only
        $(APP_SIGNED): $(BIN_FILE) $(SIGN_CONFIG_TMP)
	    @echo "[Build Mode] SPLIT (default). No customer_app, signing main app bin directly..."
	    $(SIGN_TOOL) 0 $(SIGN_CONFIG_TMP)
    endif
endif

# 从基础固件包复制出工作 fwpkg，再用 -update 更新应用 / 分区镜像
BASE_FWPKG := prebuild/application-cat1/config/um_oc.fwpkg

# Conditionally define firmware update commands. This logic is now outside of any recipe.
ifeq ($(UM_BUILD_MODE_NO_SPLIT), 1)
    # --- Commands for NO-SPLIT mode ---
    FWPKG_ECHO_MSG := @echo "Updating fwpkg in NO_SPLIT mode..."
    FWPKG_DELETE_CMD := @$(PYTHON) tools/pkg/packet_create.py -delete $(OUTPUT)/um_oc.fwpkg application_cat1_key.bin application_cat1_code.bin application_cat1_customer_app.bin || true
    ifneq ($(SUPPORT_APP_PROGRAM_A_FLAG),)
        FWPKG_UPDATE_CMD := @$(PYTHON) tools/pkg/packet_create.py -update $(OUTPUT)/um_oc.fwpkg \
			"$(APP_SIGNED)|$(APP_BURN_ADDR)|$(APP_BURN_SIZE_NO_SPLIT_WITH_CUSTOMER)|12" \
			"$(CUSTOMER_APP_FINAL)|$(CUSTOMER_APP_BURN_ADDR)|$(CUSTOMER_APP_BURN_SIZE)|12"
    else
        FWPKG_UPDATE_CMD := @$(PYTHON) tools/pkg/packet_create.py -update $(OUTPUT)/um_oc.fwpkg \
			"$(APP_SIGNED)|$(APP_BURN_ADDR)|$(APP_BURN_SIZE_NO_SPLIT_WITHOUT_CUSTOMER)|12"
    endif
else
    FWPKG_ECHO_MSG := @echo "Updating fwpkg in SPLIT mode..."
    FWPKG_DELETE_CMD := @$(PYTHON) tools/pkg/packet_create.py -delete $(OUTPUT)/um_oc.fwpkg application_sign.bin || true
    ifneq ($(SUPPORT_APP_PROGRAM_A_FLAG),)
        FWPKG_UPDATE_CMD := @$(PYTHON) tools/pkg/packet_create.py -update $(OUTPUT)/um_oc.fwpkg \
			"$(TEST_KEY_BIN)|$(TEST_KEY_BURN_ADDR)|$(A_CORE_PART_AND_SIGN_KEY_SIZE)|12" \
			"$(TEST_APP_CODE_BIN)|$(TEST_APP_CODE_BURN_ADDR)|$(TEST_APP_CODE_SIZE)|12" \
			"$(CUSTOMER_APP_FINAL)|$(CUSTOMER_APP_BURN_ADDR)|$(CUSTOMER_APP_BURN_SIZE)|12"
    else
        FWPKG_UPDATE_CMD := @$(PYTHON) tools/pkg/packet_create.py -update $(OUTPUT)/um_oc.fwpkg \
			"$(APP_SIGNED)|$(APP_BURN_ADDR)|$(APP_BURN_SIZE_NO_SPLIT_WITHOUT_CUSTOMER)|12"
    endif
endif




firmware: $(APP_SIGNED)
	@$(RM) -rf $(FIRMWARE_NAME)
	@$(CP) -rf $(BASE_FWPKG) $(OUTPUT)/um_oc.fwpkg
	$(FWPKG_ECHO_MSG)
	$(FWPKG_DELETE_CMD)
	$(FWPKG_UPDATE_CMD)
	@$(CP) $(OUTPUT)/um_oc.fwpkg $(FIRMWARE_NAME)
	@$(RM) -rf $(OUTPUT)/um_oc.fwpkg
	@echo "done building firmware."

$(BUILD_DIR)/%.o: %.c
	@echo "compile $@ ..."
	@echo "compile $< ..."
	@$(MKDIR) -p $(dir $@)
	$(CC) -o $@ -c $(CFLAGS) $(INC_DIRS) $<

clean:
	@$(RM) -rf $(OUTPUT)/build
	@$(RM) -rf $(OUTPUT)/images
	@$(RM) -rf $(wildcard $(OUTPUT)/*.fwpkg*)
	@$(RM) -rf $(wildcard $(OUTPUT)/*.txt)
	@echo "Clean complete!"
