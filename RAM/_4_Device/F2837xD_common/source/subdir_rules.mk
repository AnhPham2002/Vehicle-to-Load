################################################################################
# Automatically-generated file. Do not edit!
################################################################################

SHELL = cmd.exe

# Each subdirectory must supply rules for building sources it contributes
_4_Device/F2837xD_common/source/%.obj: ../_4_Device/F2837xD_common/source/%.asm $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Building file: "$<"'
	@echo 'Invoking: C2000 Compiler'
	"C:/ti/ccs1100/ccs/tools/compiler/ti-cgt-c2000_21.6.0.LTS/bin/cl2000" -v28 -ml -mt --cla_support=cla1 --float_support=fpu32 --tmu_support=tmu0 --vcu_support=vcu0 -O2 --fp_mode=relaxed --include_path="D:/Documents/CodeComposerStudio/V2L_2k4W/_2_Library/V2L_Lib" --include_path="D:/Documents/CodeComposerStudio/V2L_2k4W/_2_Library/Driver/Include" --include_path="D:/Documents/CodeComposerStudio/V2L_2k4W/_1_V2L/Include" --include_path="D:/Documents/CodeComposerStudio/V2L_2k4W" --include_path="C:/ti/ccs1100/ccs/tools/compiler/ti-cgt-c2000_21.6.0.LTS/include" --include_path="D:/Documents/CodeComposerStudio/V2L_2k4W/_2_Library/Math/IQmath/include" --include_path="D:/Documents/CodeComposerStudio/V2L_2k4W/_2_Library/Math/CLAmath/include" --include_path="D:/Documents/CodeComposerStudio/V2L_2k4W/_2_Library/Driver/include" --include_path="D:/Documents/CodeComposerStudio/V2L_2k4W/_3_Board/Include" --include_path="D:/Documents/CodeComposerStudio/V2L_2k4W/_4_Device/F2837xD_common/inc" --include_path="D:/Documents/CodeComposerStudio/V2L_2k4W/_4_Device/F2837xD_common/driverlib/inc" --include_path="D:/Documents/CodeComposerStudio/V2L_2k4W/_4_Device/F2837xD_headers/include" --include_path="D:/Documents/CodeComposerStudio/V2L_2k4W/_4_Device/F2837xD_common/include" --include_path="D:/Documents/CodeComposerStudio/V2L_2k4W/_4_Device/F2837xD_common/driverlib" --advice:performance=all --define=CPU1 --define=RAM -g --diag_warning=225 --diag_wrap=off --display_error_number --abi=coffabi --preproc_with_compile --preproc_dependency="_4_Device/F2837xD_common/source/$(basename $(<F)).d_raw" --include_path="D:/Documents/CodeComposerStudio/V2L_2k4W/RAM/syscfg" --obj_directory="_4_Device/F2837xD_common/source" $(GEN_OPTS__FLAG) "$<"
	@echo 'Finished building: "$<"'
	@echo ' '

_4_Device/F2837xD_common/source/%.obj: ../_4_Device/F2837xD_common/source/%.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Building file: "$<"'
	@echo 'Invoking: C2000 Compiler'
	"C:/ti/ccs1100/ccs/tools/compiler/ti-cgt-c2000_21.6.0.LTS/bin/cl2000" -v28 -ml -mt --cla_support=cla1 --float_support=fpu32 --tmu_support=tmu0 --vcu_support=vcu0 -O2 --fp_mode=relaxed --include_path="D:/Documents/CodeComposerStudio/V2L_2k4W/_2_Library/V2L_Lib" --include_path="D:/Documents/CodeComposerStudio/V2L_2k4W/_2_Library/Driver/Include" --include_path="D:/Documents/CodeComposerStudio/V2L_2k4W/_1_V2L/Include" --include_path="D:/Documents/CodeComposerStudio/V2L_2k4W" --include_path="C:/ti/ccs1100/ccs/tools/compiler/ti-cgt-c2000_21.6.0.LTS/include" --include_path="D:/Documents/CodeComposerStudio/V2L_2k4W/_2_Library/Math/IQmath/include" --include_path="D:/Documents/CodeComposerStudio/V2L_2k4W/_2_Library/Math/CLAmath/include" --include_path="D:/Documents/CodeComposerStudio/V2L_2k4W/_2_Library/Driver/include" --include_path="D:/Documents/CodeComposerStudio/V2L_2k4W/_3_Board/Include" --include_path="D:/Documents/CodeComposerStudio/V2L_2k4W/_4_Device/F2837xD_common/inc" --include_path="D:/Documents/CodeComposerStudio/V2L_2k4W/_4_Device/F2837xD_common/driverlib/inc" --include_path="D:/Documents/CodeComposerStudio/V2L_2k4W/_4_Device/F2837xD_headers/include" --include_path="D:/Documents/CodeComposerStudio/V2L_2k4W/_4_Device/F2837xD_common/include" --include_path="D:/Documents/CodeComposerStudio/V2L_2k4W/_4_Device/F2837xD_common/driverlib" --advice:performance=all --define=CPU1 --define=RAM -g --diag_warning=225 --diag_wrap=off --display_error_number --abi=coffabi --preproc_with_compile --preproc_dependency="_4_Device/F2837xD_common/source/$(basename $(<F)).d_raw" --include_path="D:/Documents/CodeComposerStudio/V2L_2k4W/RAM/syscfg" --obj_directory="_4_Device/F2837xD_common/source" $(GEN_OPTS__FLAG) "$<"
	@echo 'Finished building: "$<"'
	@echo ' '


