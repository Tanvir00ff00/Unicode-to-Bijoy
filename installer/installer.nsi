; ============================================================
; Unicode to Bijoy Converter - NSIS Installer Script
; Stylish Modern UI 2 installer
; ============================================================

!include "MUI2.nsh"
!include "LogicLib.nsh"

; ---- App Info -----------------------------------------------
!define APP_NAME        "Unicode to Bijoy Converter"
!define APP_VERSION     "1.0.0"
!define APP_PUBLISHER   "Tanvir"
!define APP_URL         "https://github.com"
!define APP_EXE         "UnicodeToBijoy.exe"
!define REG_KEY         "Software\Microsoft\Windows\CurrentVersion\Uninstall\UnicodeToBijoy"

; ---- Installer Output ----------------------------------------
Name            "${APP_NAME}"
OutFile         "..\release\UnicodeToBijoy_Setup_v${APP_VERSION}.exe"
InstallDir      "$PROGRAMFILES64\UnicodeToBijoy"
InstallDirRegKey HKLM "${REG_KEY}" "InstallLocation"
RequestExecutionLevel admin
SetCompressor    /SOLID lzma
SetCompressorDictSize 32

; ---- Modern UI 2 Settings ------------------------------------
!define MUI_ABORTWARNING
!define MUI_ICON            "..\assets\app.ico"
!define MUI_UNICON          "..\assets\app.ico"

; Welcome page
!define MUI_WELCOMEFINISHPAGE_BITMAP    "..\assets\installer_banner.bmp"
!define MUI_WELCOMEPAGE_TITLE           "Welcome to ${APP_NAME} Setup"
!define MUI_WELCOMEPAGE_TEXT            "This wizard will guide you through the installation of $\r$\n$\r$\n${APP_NAME} v${APP_VERSION}$\r$\n$\r$\nConvert Bengali text between Unicode and Bijoy (SutonnyMJ) encoding — with accurate conjunct and ref support.$\r$\n$\r$\nClick Next to continue."

; Finish page
!define MUI_FINISHPAGE_TITLE            "Installation Complete!"
!define MUI_FINISHPAGE_TEXT             "${APP_NAME} has been installed successfully.$\r$\n$\r$\nClick Finish to close this wizard."
!define MUI_FINISHPAGE_RUN              "$INSTDIR\${APP_EXE}"
!define MUI_FINISHPAGE_RUN_TEXT         "Launch ${APP_NAME}"
!define MUI_FINISHPAGE_LINK             "View on GitHub"
!define MUI_FINISHPAGE_LINK_LOCATION    "${APP_URL}"

; Header image
!define MUI_HEADERIMAGE
!define MUI_HEADERIMAGE_RIGHT
!define MUI_HEADERIMAGE_BITMAP          "..\assets\installer_header.bmp"

; Colors
!define MUI_BGCOLOR                     "1E3C72"
!define MUI_TEXTCOLOR                   "FFFFFF"

; ---- Pages ---------------------------------------------------
!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_LICENSE           "..\assets\LICENSE.txt"
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_INSTFILES
!insertmacro MUI_PAGE_FINISH

; Uninstall pages
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES

; ---- Language ------------------------------------------------
!insertmacro MUI_LANGUAGE "English"

; ---- Version Info --------------------------------------------
VIProductVersion "${APP_VERSION}.0"
VIAddVersionKey  "ProductName"      "${APP_NAME}"
VIAddVersionKey  "ProductVersion"   "${APP_VERSION}"
VIAddVersionKey  "CompanyName"      "${APP_PUBLISHER}"
VIAddVersionKey  "FileDescription"  "${APP_NAME} Installer"
VIAddVersionKey  "FileVersion"      "${APP_VERSION}"
VIAddVersionKey  "LegalCopyright"   "Copyright 2025 ${APP_PUBLISHER}"

; ---- Install Section -----------------------------------------
Section "MainSection" SEC_MAIN
    SetOutPath "$INSTDIR"

    ; Core executable
    File "..\build\${APP_EXE}"

    ; Bijoy font files
    SetOutPath "$INSTDIR\font\Bijoy Font"
    File /r "..\font\Bijoy Font\*.*"

    SetOutPath "$INSTDIR"

    ; Write uninstaller
    WriteUninstaller "$INSTDIR\Uninstall.exe"

    ; Registry: Add/Remove Programs entry
    WriteRegStr   HKLM "${REG_KEY}" "DisplayName"      "${APP_NAME}"
    WriteRegStr   HKLM "${REG_KEY}" "DisplayVersion"   "${APP_VERSION}"
    WriteRegStr   HKLM "${REG_KEY}" "Publisher"        "${APP_PUBLISHER}"
    WriteRegStr   HKLM "${REG_KEY}" "InstallLocation"  "$INSTDIR"
    WriteRegStr   HKLM "${REG_KEY}" "UninstallString"  '"$INSTDIR\Uninstall.exe"'
    WriteRegStr   HKLM "${REG_KEY}" "DisplayIcon"      '"$INSTDIR\${APP_EXE}"'
    WriteRegDWORD HKLM "${REG_KEY}" "NoModify"         1
    WriteRegDWORD HKLM "${REG_KEY}" "NoRepair"         1

    ; Desktop shortcut
    CreateShortCut "$DESKTOP\${APP_NAME}.lnk" "$INSTDIR\${APP_EXE}" "" "$INSTDIR\${APP_EXE}" 0

    ; Start Menu
    CreateDirectory "$SMPROGRAMS\${APP_NAME}"
    CreateShortCut  "$SMPROGRAMS\${APP_NAME}\${APP_NAME}.lnk"   "$INSTDIR\${APP_EXE}" "" "$INSTDIR\${APP_EXE}" 0
    CreateShortCut  "$SMPROGRAMS\${APP_NAME}\Uninstall.lnk"     "$INSTDIR\Uninstall.exe"

SectionEnd

; ---- Uninstall Section ---------------------------------------
Section "Uninstall"
    Delete "$INSTDIR\${APP_EXE}"
    Delete "$INSTDIR\Uninstall.exe"
    RMDir /r "$INSTDIR\font"
    RMDir "$INSTDIR"

    Delete "$DESKTOP\${APP_NAME}.lnk"
    Delete "$SMPROGRAMS\${APP_NAME}\${APP_NAME}.lnk"
    Delete "$SMPROGRAMS\${APP_NAME}\Uninstall.lnk"
    RMDir  "$SMPROGRAMS\${APP_NAME}"

    DeleteRegKey HKLM "${REG_KEY}"
SectionEnd
