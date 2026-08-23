TARGETS=all clean translations install uninstall package tar
.PHONY: $(TARGETS) debian

$(TARGETS):
	cd build && $(MAKE) $@

debian:
	rm -rf debian/patches; rm ../koverartist_*; rm -rf ../koverartist.examples; \
	./configure && make package
	mv examples ../koverartist.examples; \
	debuild -S; rc=$!; mv ../koverartist.examples examples; exit $rc
