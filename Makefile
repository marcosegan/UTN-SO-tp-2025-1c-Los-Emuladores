# Binarios
CPU=cpu/bin/cpu
IO=io/bin/io
KERNEL=kernel/bin/kernel
MEMORIA=memoria/bin/memoria

# Dependencias
DEP_CPU=$(shell find cpu/src -iregex ".*\.c\|.*\.h")
DEP_IO=$(shell find io/src -iregex ".*\.c\|.*\.h")
DEP_KERNEL=$(shell find kernel/src -iregex ".*\.c\|.*\.h")
DEP_MEMORIA=$(shell find memoria/src -iregex ".*\.c\|.*\.h")
DEP_UTILS =$(shell find utils/src -iregex ".*\.c\|.*\.h")

TARGET=debug

.PHONY: all run

all: $(CPU) $(IO) $(KERNEL) $(MEMORIA)

run: all
	./run.sh

borrar_logs:
	find -iname '*.log' -exec rm -v \{\} \;

clean:
	$(MAKE) clean -C cpu
	$(MAKE) clean -C io
	$(MAKE) clean -C kernel
	$(MAKE) clean -C memoria
	$(MAKE) clean -C utils

$(CPU): $(DEP_UTILS) $(DEP_CPU)
	$(MAKE) $(TARGET) -C utils
	$(MAKE) $(TARGET) -C cpu

$(IO): $(DEP_UTILS) $(DEP_IO)
	$(MAKE) $(TARGET) -C utils
	$(MAKE) $(TARGET) -C io

$(KERNEL): $(DEP_UTILS) $(DEP_KERNEL)
	$(MAKE) $(TARGET) -C utils
	$(MAKE) $(TARGET) -C kernel

$(MEMORIA): $(DEP_UTILS) $(DEP_MEMORIA)
	$(MAKE) $(TARGET) -C utils
	$(MAKE) $(TARGET) -C memoria
