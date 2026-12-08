# Builds use the qmk CLI and its qmk_firmware checkout; this directory is
# registered once as the overlay with `make setup`.

planck  = planck/rev5
preonic = preonic/rev3_drop
reviung = reviung/reviung41

.PHONY: all setup planck preonic reviung

all: planck preonic reviung

setup:
	qmk config user.overlay_dir="$(CURDIR)"

planck preonic reviung:
	qmk compile -kb $($@) -km lobre

flash-%:
	qmk flash -kb $($*) -km lobre
