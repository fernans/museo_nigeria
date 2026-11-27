:: What's The Problem app launcher
:: - launches app
:: - set's app params including app id, master/slave flag, log level

ECHO OFF
TITLE From Farm To Prison
ECHO starting app with params
ECHO ...

:: Start app with params
:: -xmlPath		string path to XML content file
:: -logLevel	0 - 5 (OF_LOG_VERBOSE, OF_LOG_NOTICE, OF_LOG_WARNING, OF_LOG_ERROR, OF_LOG_FATAL_ERROR, OF_LOG_SILENT)
:: -fullScreen	0 | 1
:: -logToFile	0 | 1
"..\..\artefact.exe" -xmlPath="content/media/From Farm to Prison/from farm to prison.xml" -width=1920 -height=1080 -logLevel=3 -fullScreen=1 -logToFile=1