compile_tools 目录内为编译相关的工具，一般不随SDK更新而改变，若要将其放到其他目录，需要同步修改 build.bat 中的 COMPILE_TOOLS_DIR 的值 ，将其改成编译工具所在目录。

编译方法：
1、确保 build.bat 中的 COMPILE_TOOLS_DIR 是编译工具所在目录。
2、在 build.bat 所在目录打开cmd 命令行
3、执行编译脚本 
     build.bat app  表示编译app。
     build.bat firmware 表示打包。
     build.bat all  表示编译app加上打包。
     build.bat clean  表示清除编译结果。


注意：
    application-cat1      代表 UMA223-H9 ，flash 大小为 2MB
    application-cat1-tts  代表 UMA223-H7 ，flash 大小为 4MB
