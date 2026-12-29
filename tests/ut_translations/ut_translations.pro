#-----------------------------------------------------------------------------
# Project file for test ut_translations: needs only the .qm files of ../../translations
#-----------------------------------------------------------------------------

TEMPLATE = app
TARGET = ut_translations
QT = core testlib
CONFIG += testcase

SOURCES += ut_translations.cpp

DEFINES += TRANSLATIONS_DIR=\\\"$$_PRO_FILE_PWD_/../../translations\\\"

DESTDIR = ../bin

!include( ../../common-installs-config.pri ) : \
    error( "Unable to include common-installs-config.pri!" )
target.path = /opt/tests/commhistory-daemon
