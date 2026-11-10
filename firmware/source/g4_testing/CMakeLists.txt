create_can_node_lib(ONBOARDING)

add_firmware_component(
    NAME g4_testing
    LINKER_SCRIPT "ONBOARDING"
    LIBS "can_node_ONBOARDING;CMSIS_G474;PHAL_G474;RTOS_G474"
)
