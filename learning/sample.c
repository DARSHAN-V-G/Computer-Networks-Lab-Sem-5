/*
Arya is building a TCP-based Echo Chat System in C. This system allows a client to send messages to a server, which then echoes the messages back. The chat continues until the client sends the message "bye", upon which both the client and server terminate the connection.



Your task is to implement a TCP echo server-client communication where:

The client sends messages to the server.
The server echoes those messages back to the client.
When the client sends "bye", both the client and server terminate the connection.


The connection between the server and client should use TCP sockets.

Input format :
The client sends multiple lines of text (messages) as input to the server.

The sequence ends when the client sends the message "bye".

Output format :
The first line of output from the client:

"[EchoClient] Connected to server."



For each message sent and echoed by the server, the client outputs:

"[EchoClient] Echoed by server: <message>"



For the server, the output is as follows:

"[EchoServer] Waiting for client..."

"[EchoServer] Client connected."

For each message received, the server outputs:

"[EchoServer] Message received: <message>"



When the client sends "bye", the output will be:



"[EchoClient] Echoed by server: bye"

Then:

[EchoClient] Chat ended.



Refer to the sample output for the formatting specifications.

Code constraints :
Must be a single .c file, using fork() for server and client.

Must use TCP sockets (SOCK_STREAM).

Must use loopback IP (127.0.0.1) only.

Newlines and spacing in the output must match exactly as shown.

Do not use sleep() or artificial delays to manipulate output order.

Sample test cases :
Input 1 :
Hello
bye
Output 1 :
[EchoClient] Connected to server.
[EchoClient] Echoed by server: Hello

[EchoServer] Waiting for client...
[EchoServer] Client connected.
[EchoServer] Message received: Hello

[EchoServer] Message received: bye

[EchoClient] Echoed by server: bye

[EchoClient] Chat ended.
*/