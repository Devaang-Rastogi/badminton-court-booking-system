all: server client

server: Server/server.c Server/server_handlers.c Server/server_storage.c
	gcc -I. -pthread Server/server.c Server/server_handlers.c Server/server_storage.c -o server

client: Client/client.c Client/client_booking.c
	gcc -I. Client/client.c Client/client_booking.c -o client

clean:
	rm -f server client *.o
