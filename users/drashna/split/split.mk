ifeq ($(strip $(SPLIT_KEYBOARD)), yes)
    CUSTOM_SPLIT_TRANSPORT_SYNC ?= yes
    ifeq ($(strip $(CUSTOM_SPLIT_TRANSPORT_SYNC)), yes)
        SRC += $(USER_PATH)/split/transport_sync.c
        OPT_DEFS += -DCUSTOM_SPLIT_TRANSPORT_SYNC
        CONFIG_H += $(USER_PATH)/split/config.h
    endif
    # Raise the split transaction limit from 5 bits (32) to 7 bits (128) on chibios, and restore it on other platforms
    SPLIT_TRANSACTION_ID_FILE := $(TOP_DIR)/quantum/split_common/transaction_id_define.h
    ifeq ($(PLATFORM_KEY),chibios)
        _ := $(shell grep -q 'NUM_TOTAL_TRANSACTIONS <= (1 << 5)' "$(SPLIT_TRANSACTION_ID_FILE)" && sed -i 's/NUM_TOTAL_TRANSACTIONS <= (1 << 5)/NUM_TOTAL_TRANSACTIONS <= (1 << 7)/; s/only use 5 bits for transaction/only use 7 bits for transaction/' "$(SPLIT_TRANSACTION_ID_FILE)")
    else
        _ := $(shell grep -q 'NUM_TOTAL_TRANSACTIONS <= (1 << 7)' "$(SPLIT_TRANSACTION_ID_FILE)" && sed -i 's/NUM_TOTAL_TRANSACTIONS <= (1 << 7)/NUM_TOTAL_TRANSACTIONS <= (1 << 5)/; s/only use 7 bits for transaction/only use 5 bits for transaction/' "$(SPLIT_TRANSACTION_ID_FILE)")
    endif
endif
