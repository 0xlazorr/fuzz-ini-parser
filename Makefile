CC ?= clang
CFLAGS = -g -O1 -Wall -Wextra -Werror

fuzz: fuzz_ini.c ini.c ini.h
	$(CC) $(CFLAGS) -fsanitize=fuzzer,address,undefined ini.c fuzz_ini.c -o fuzz_ini

test: tests/test_ini.c ini.c ini.h
	$(CC) $(CFLAGS) -fsanitize=address,undefined ini.c tests/test_ini.c -o test_ini
	./test_ini

coverage: tests/test_ini.c ini.c ini.h
	$(CC) $(CFLAGS) -fprofile-instr-generate -fcoverage-mapping ini.c tests/test_ini.c -o test_ini_cov
	LLVM_PROFILE_FILE="ini.profraw" ./test_ini_cov
	llvm-profdata merge -sparse ini.profraw -o ini.profdata
	llvm-cov report ./test_ini_cov -instr-profile=ini.profdata
