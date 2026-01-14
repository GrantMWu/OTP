# Compiler
CC = gcc
CFLAGS = -Wall -Wextra -g

# Source files
HELPERS = helpers.c
ENC_CLIENT = enc_client.c $(HELPERS)
ENC_SERVER = enc_server.c $(HELPERS)
DEC_CLIENT = dec_client.c $(HELPERS)
DEC_SERVER = dec_server.c $(HELPERS)
KEYGEN = keygen.c 

# Targets
all: enc_client enc_server dec_client dec_server keygen

enc_client: $(ENC_CLIENT)
	$(CC) $(CFLAGS) -o enc_client $(ENC_CLIENT)

enc_server: $(ENC_SERVER)
	$(CC) $(CFLAGS) -o enc_server $(ENC_SERVER)

dec_client: $(DEC_CLIENT)
	$(CC) $(CFLAGS) -o dec_client $(DEC_CLIENT)

dec_server: $(DEC_SERVER)
	$(CC) $(CFLAGS) -o dec_server $(DEC_SERVER)

keygen: $(KEYGEN)
	$(CC) $(CFLAGS) -o keygen $(KEYGEN)

# Clean up compiled binaries
clean:
	rm -f enc_client enc_server dec_client dec_server keygen

