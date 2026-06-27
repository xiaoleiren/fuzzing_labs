CC = clang
CFLAGS ?= -g -O1 -Wall -Wextra -Isrc
SAN ?= -fsanitize=address,undefined

.PHONY: all fuzzer repro cbmc-model-compile self-check clean

all: fuzzer repro cbmc-model-compile

bin:
	mkdir -p bin

fuzzer: bin
	$(CC) $(CFLAGS) $(SAN) -fsanitize=fuzzer harnesses/fuzz_packet.c src/packet_decoder.c -o bin/fuzz_packet

repro: bin
	$(CC) $(CFLAGS) $(SAN) harnesses/standalone_repro.c src/packet_decoder.c -o bin/repro_packet

cbmc-model-compile: bin
	$(CC) $(CFLAGS) -D__CPROVER__ -fsyntax-only harnesses/cbmc_harness.c src/packet_decoder_cbmc.c

self-check: all
	./scripts/self_check.sh

clean:
	rm -rf bin artifacts coverage *.profraw *.profdata
