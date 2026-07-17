CC ?= gcc

BASE_FLAGS := -std=gnu11 -O0 -g3 -Wall -Wextra \
	-fno-omit-frame-pointer \
	-U_FORTIFY_SOURCE -D_FORTIFY_SOURCE=0 \
	-Wl,-z,noexecstack
NON_PIE_FLAGS := -fno-pie -no-pie
PIE_FLAGS := -fPIE -pie
WARNING_FLAGS := -Wno-stringop-overflow -Wno-stringop-overread

.PHONY: all clean course1 lab1 lab2 course2 course2-lab1 course2-lab2 protections

all: course1 course2

build:
	mkdir -p build

course1: lab1 lab2

lab1: build
	$(CC) $(BASE_FLAGS) $(NON_PIE_FLAGS) $(WARNING_FLAGS) -fno-stack-protector \
		-o course1/lab1-data-overflow/lab1 course1/lab1-data-overflow/challenge.c
	cp course1/lab1-data-overflow/lab1 build/lab1

lab2: build
	$(CC) $(BASE_FLAGS) $(NON_PIE_FLAGS) $(WARNING_FLAGS) -fno-stack-protector \
		-o course1/lab2-ret2win/lab2 course1/lab2-ret2win/challenge.c
	cp course1/lab2-ret2win/lab2 build/lab2

course2: course2-lab1 course2-lab2

course2-lab1: build
	$(CC) $(BASE_FLAGS) $(PIE_FLAGS) $(WARNING_FLAGS) -fno-stack-protector \
		-o course2/lab1-pie-data-ret2win/lab1 course2/lab1-pie-data-ret2win/challenge.c
	cp course2/lab1-pie-data-ret2win/lab1 build/course2-lab1

course2-lab2: build
	$(CC) $(BASE_FLAGS) $(NON_PIE_FLAGS) $(WARNING_FLAGS) -fstack-protector-all \
		-o course2/lab2-canary-bypass/lab2 course2/lab2-canary-bypass/challenge.c
	cp course2/lab2-canary-bypass/lab2 build/course2-lab2

protections: all
	@for binary in build/lab1 build/lab2 build/course2-lab1 build/course2-lab2; do \
		echo "$$binary"; \
		file "$$binary"; \
		readelf -h "$$binary" | grep 'Type:'; \
		readelf -W -l "$$binary" | grep GNU_STACK; \
		if readelf -Ws "$$binary" | grep -q __stack_chk_fail; then \
			echo "Canary: yes"; \
		else \
			echo "Canary: no"; \
		fi; \
	done

clean:
	@if [ -d build ]; then find build -mindepth 1 -maxdepth 1 -exec rm -rf {} +; fi
