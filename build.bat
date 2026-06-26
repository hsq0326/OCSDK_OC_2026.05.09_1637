:: compile script
@set temp_path=%path%

set COMPILE_TOOLS_DIR=%~dp0\compile_tools
@call :add_path %COMPILE_TOOLS_DIR%\utils
@call :add_path %COMPILE_TOOLS_DIR%\linx-llvm-binary-release-win-musl\bin
@call :add_path %COMPILE_TOOLS_DIR%\linx-llvm-binary-release-win-musl\bin\riscv32
@call :add_path %COMPILE_TOOLS_DIR%\python
@call :add_path %~dp0\tools\sign_tool

set ROOT_DIR=%~dp0

@set GNUMAKE_PATH=%COMPILE_TOOLS_DIR%\utils\
@set log_dir=out/logs

@if "%1"=="app" (
	@set option=%1
) else if "%1"=="firmware" (
	@set option=%1
) else if "%1"=="all" (
	@set option=%1
) else if "%1"=="clean" (
	@set option=%1
) else if "%1"=="customer_app" (
	@set option=%1
) else (
	@echo parameter error!
	@goto help
)

@echo off
@set "COMPILE_TYPE="
@set LAST_COMPILE=out\last_compile.txt

REM 当文件存在时获取保存的类型进行编译，省略每次编译选择的操作
if exist %LAST_COMPILE% (
    set /P COMPILE_TYPE=<%LAST_COMPILE%
    goto StartCompile
)

setlocal enabledelayedexpansion
set /A counter=0
@echo ====================================
@echo = application-cat1     - UMA223-H9 =
@echo = application-cat1-tts - UMA223-H7 =
@echo ====================================
@echo Select Compile Type
@echo.
for /D %%i in ("prebuild\app*") do (
	set /A counter+=1
	echo !counter!: %%~nxi
	set exe[!counter!]=%%i
)
echo q: Exit Build
@echo.
set /P NUM="enter Compile Type number: "
if "%NUM%" EQU "q" goto End
set "COMPILE_TYPE=!exe[%NUM%]!"
if "%COMPILE_TYPE%" EQU "" echo [ERROR]Unknow select: %NUM%, please try again! && goto End
endlocal & set "COMPILE_TYPE=%COMPILE_TYPE%"
@echo.

:StartCompile
@md "out" 2>nul
@echo %COMPILE_TYPE%>%LAST_COMPILE%
@set Make_file=%COMPILE_TYPE%\Makefile
@echo on

@%COMPILE_TOOLS_DIR%\utils\mkdir -p out/logs/
@%COMPILE_TOOLS_DIR%\utils\mkdir -p out/images/
@make ROOT_DIR=%ROOT_DIR% COMPILE_TOOLS_DIR=%COMPILE_TOOLS_DIR% -f %Make_file% %option% 2>&1 | tee %log_dir%/log.txt

@goto End

:add_path
@(echo ";%PATH%;" | find /C /I ";%1;" > nul) || set "PATH=%1;%PATH%"
@goto :eof

:help
@echo usage:build.bat param1 [param2]
@echo  	  app			    //build app
@echo  	  firmware 		    //packaging firmware
@echo  	  all			    //build app and packaging firmware
@echo  	  customer_app	    //build customer_app partition bin
@echo  	  clean			    //clean all

:End
@echo.