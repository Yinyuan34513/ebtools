# Build the freebsd-tips fortune data file using the locally built strfile.
#
# Invoked by the fortune/ Makefile, after strfile has been built.
# The source freebsd-tips is the raw fortune text; strfile -Cs indexes it
# in place (the base tree keeps the indexed file in the repository).

STRFILE=	../strfile/strfile

all: freebsd-tips.dat

freebsd-tips.dat: freebsd-tips $(STRFILE)
	$(STRFILE) -Cs freebsd-tips freebsd-tips.dat

clean:
	rm -f freebsd-tips.dat

.PHONY: all clean