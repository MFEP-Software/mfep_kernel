if(NOT DEFINED EMU OR NOT DEFINED FIRMWARE)
    message(FATAL_ERROR "error")
endif()

execute_process(
    COMMAND "${EMU}" "${FIRMWARE}"
        -arch m33
        -sdd thermometer:temp=25,i2c=0,addr=0x48
        -timeout 2
    RESULT_VARIABLE emulator_result
    OUTPUT_VARIABLE emulator_stdout
    ERROR_VARIABLE emulator_stderr
)

string(FIND "${emulator_stdout}" "SPI: sent 165, received 255" spi_result)
string(FIND "${emulator_stdout}" "I2C: TMP102 at 0x48: 25 C" i2c_result)
if(spi_result EQUAL -1 OR i2c_result EQUAL -1)
    message(FATAL_ERROR
        "error: ${emulator_result})\n"
        "stdout:\n${emulator_stdout}\nstderr:\n${emulator_stderr}")
endif()

message(STATUS "SPI sucess")
message(STATUS "I2C sucess")
message(STATUS "error")
