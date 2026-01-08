#include <asm-generic/socket.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main()
{
	// declare vars
	// server_file_descriptor - everything treated like a file
	// notice the fd just an int
	// the OS creates a socket and returns the num represented by it
	// that num is used by read(), write(), send(),	recv(), close()
	int server_fd, client_fd;
	// sockaddr_in stores both ipv4 addr and the port (filled in binding)
	struct sockaddr_in server_addr, client_addr;
	// store the size of client_addr, later at accept()
	// the OS writes the connection metadata into memory
	socklen_t client_len = sizeof(client_addr);
	char buffer[BUFFER_SIZE];

	// 1. creating socket
	// AF_INET - IPv4
	// SOCK_STREAM - TCP
	// 0 - default protocol
	server_fd = socket(AF_INET, SOCK_STREAM, 0);
	if (server_fd < 0) {
		perror("socket");
		exit(EXIT_FAILURE);
	}

	// reuse addr
	int opt = 1;
	setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

	// 2. binding 
	// configuring server
	// ipv4 conn, accept connection from any ip
	// convert port to network format htons
	// converting computers native host byte order (little endian)
	// to standard network byte order (big endian)
	server_addr.sin_family = AF_INET;
	server_addr.sin_addr.s_addr = INADDR_ANY; // 0.0.0.0
	server_addr.sin_port = htons(PORT);

	if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
		perror("bind");
		close(server_fd);
		exit(EXIT_FAILURE);
	}

	// 3. listen
	// 5 - max clients
	if (listen(server_fd, 5) < 0) {
		perror("listen");
		close(server_fd);
		exit(EXIT_FAILURE);
	}

	printf("Server listening on port %d...\n", PORT);

	// 4. accept client
	client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
	if (client_fd < 0) {
		perror("accept");
		close(server_fd);
		exit(EXIT_FAILURE);
	}

	printf("Client connected\n");

	// 5. receive and echo data
	while (1) {
		memset(buffer, 0, BUFFER_SIZE);
		ssize_t bytes = recv(client_fd, buffer, BUFFER_SIZE, 0);

		if (bytes <= 0) {
			break;
		}

		printf("Received: %s", buffer);
		send(client_fd, buffer, bytes, 0);
	}

	printf("Client disconnected\n");

	// 6. cleanup
	close(client_fd);
	close(server_fd);

	return EXIT_SUCCESS;
}
