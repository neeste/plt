# PLT makefile for Mac
#
# make package requires installation of Packages
# http://s.sudre.free.fr/Software/Packages/about.html

APP=~/Applications
ARC=../../archive
BLD=build/Release
DST=../../dist
PKG=package/Plt.pkg
PM=/usr/local/bin/packagesbuild
HELP_DIR=Plt.help
HELP_IDX=Plt.help/Contents/Resources/PltHelp.helpindex 

TPLTF = axanno.c axes1.c axes2.c axes3.c axes4.c axes5.c axgrid.c axline.c \
	axtick.c bindat.c cincl.h cnglun.c dattim.c defpar.c doplot.c \
	errbar.c filetime.c fort.h getdat.c getmsg.c getnum.c getstr.c \
	histo.c ifmt.c indata.c indx.c iscan.c labchr.c label.c labpos.c \
	linetp.c linplt.c lookup.c namfil.c numb2.c nxtlin.c opninc.c \
	output.h plt.h pltblk.h pltkey.c polygon.c proces.c putmsg.c rect.c \
	setaxpar.c setprm.c setsiz.c setup.c shadeare.c smooth.c sort.c \
	stnmpm.c sttxpm.c tplt.c version.h wave.c wrprml.c xpos.c
OUT_F = area.c clip.h copa.h cview.h cwind.h d0.c d1.c d2.c d3.c d5.c \
	d6.c d7.c d8.c d9.c dbind.h device.h dranodes.c dshlin.c emf.h \
	font.h font0.c font11.c fort.h gdi.h getarc.c getbox.c hatchare.c \
	hollowar.c inqopa.c line.c marker.c md.c opnout.c otrans.c \
	output.c output.h penwid.c pythag.c resetout.c \
	setopa.c sindeg.c skqtxx.c sktext.c solidare.c sound.c symbol.c \
	text.c tpcl.c tppcl.c winout.h

version:
	perl version.pl

build: version 
	rm -rf build
	mkdir -p build/Release/Plt.app/Contents/MacOS
	mkdir -p build/Release/Plt.app/Contents/Resources
	clang -arch x86_64 -arch arm64 -O2 -framework Cocoa -framework CoreText -framework UniformTypeIdentifiers -Wstrict-prototypes -Wdeprecated-non-prototype -o build/Release/Plt.app/Contents/MacOS/Plt macplt.m d4mac.c $$(echo "$(TPLTF)" | tr ' ' '\n' | grep '\.c$$' | sed 's|^|../tplt/|') $$(echo "$(OUT_F)" | tr ' ' '\n' | grep '\.c$$' | sed 's|^|../out/|') -I. -I../out -I../tplt
	@VER=$$(grep 'define REV' ../tplt/version.h | sed 's/.*Version: \([0-9.]*\).*/\1/') ; \
	VDT=$$(grep 'define REV' ../tplt/version.h | sed 's/.*Date: \([^"]*\).*/\1/') ; \
	echo '<?xml version="1.0" encoding="UTF-8"?><!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd"><plist version="1.0"><dict><key>CFBundleExecutable</key><string>Plt</string><key>CFBundleIdentifier</key><string>com.steveneely.Plt</string><key>CFBundleIconFile</key><string>Plt.icns</string><key>CFBundleName</key><string>Plt</string><key>CFBundlePackageType</key><string>APPL</string><key>CFBundleShortVersionString</key><string>'$$VER'</string><key>CFBundleVersion</key><string>'$$VER'</string><key>NSHumanReadableCopyright</key><string>Date: '$$VDT'</string><key>NSPrincipalClass</key><string>NSApplication</string><key>CFBundleHelpBookFolder</key><string>Plt.help</string><key>CFBundleHelpBookName</key><string>Plt Manual</string><key>CFBundleDocumentTypes</key><array><dict><key>CFBundleTypeExtensions</key><array><string>plt</string></array><key>CFBundleTypeIconFile</key><string>Plt.icns</string><key>CFBundleTypeName</key><string>PLT Script</string><key>CFBundleTypeRole</key><string>Editor</string><key>LSHandlerRank</key><string>Owner</string><key>LSItemContentTypes</key><array><string>com.steveneely.plt-script</string></array></dict></array><key>UTExportedTypeDeclarations</key><array><dict><key>UTTypeIdentifier</key><string>com.steveneely.plt-script</string><key>UTTypeDescription</key><string>PLT Script</string><key>UTTypeConformsTo</key><array><string>public.text</string></array><key>UTTypeTagSpecification</key><dict><key>public.filename-extension</key><array><string>plt</string></array></dict></dict></array></dict></plist>' > build/Release/Plt.app/Contents/Info.plist
	cp Plt.icns build/Release/Plt.app/Contents/Resources/
	cp -R Plt.help build/Release/Plt.app/Contents/Resources/
	chmod -R a+rX build/Release/Plt.app
	xattr -cr build/Release/Plt.app
	codesign -s - --force --deep build/Release/Plt.app

package: build 
	rm -rf package/BTNRH
	mkdir package/BTNRH
	cp logo.plt package/BTNRH
	cp -a build/Release/Plt.app package/BTNRH
	$(PM) package/Plt.pkgproj

install: package
	sudo installer -pkg $(PKG) -target /
	sudo chmod -R a+rX /Applications/BTNRH/Plt.app
	sudo xattr -cr /Applications/BTNRH/Plt.app
	sudo codesign -s - --force --deep /Applications/BTNRH/Plt.app

install_pkg:
	installer -pkg $(PKG) -target /
	chmod -R a+rX /Applications/BTNRH/Plt.app
	xattr -cr /Applications/BTNRH/Plt.app
	codesign -s - --force --deep /Applications/BTNRH/Plt.app

zipmac: package
	zip -jr plt-mac $(PKG) README.txt

dist: zipmac 
	mkdir -p $(DST) $(ARC)
	mv -f plt-*.zip $(DST)
	cp $(DST)/plt*.zip $(ARC)


help:
	hiutil -Caf $(HELP_IDX) $(HELP_DIR)

clean:
	rm -f *~ package/*.pkg
	rm -rf package/BTNRH
	rm -rf build

