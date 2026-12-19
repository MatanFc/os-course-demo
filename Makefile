# Run a target in every assignment folder that has a Makefile.
ASSIGNMENTS := $(patsubst %/Makefile,%,$(wildcard assignments/*/Makefile))

all test check clean:
	@set -e; for d in $(ASSIGNMENTS); do \
		echo "== $$d"; $(MAKE) -s -C $$d $@; \
	done

.PHONY: all test check clean
