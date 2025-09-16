# tiny-serve (mini TCP server toy project from scratch)

## This is a little side project where I am building a mini tcp server very close to the metal, using raw sockets, syscalls and I/O

### The idea is not to create production-level web server, Apache, Nginx, Lighttpd all exist as they are supreme tools for the same, but this is to explore the low level of how TCP/IP sockets work, protocols and parsing implementation, I/O multiplexing, ownership of state and data objects at low level, etc.

## libc system calls
#### a) Networking / Socket --> socket(), bind(), accept(), listen(), getaddrinfo(), connect(), setsockopt()
#### b) I/O and Multiplexing calls --> read(), write(), send()/recv(), close(), epoll()
#### c) Process and Threads --> sigaction(), waitpid(), fork(), pthread_create()
#### d) Static File Serving (zero-copy strategy) (optional) --> sendfile(), splice()



### What this project covers
1. Implementation of how clients and server programs talk over the network with TCP/IP sockets
2. Designing and Implementing a tiny custom length-prefixed protocol (RESP style, inspired by Redis) to define the language of communication
3. Parsing flow, implementing one-shot parsing as well as incremental parsing, maintaining a Parser State Machine
4. playing with low level ideas of system-calls involved with sockets, I/O flow and connection management
5. Implementing epoll based I/O multiplexing, increasing huge performance by making the server less I/O bound
6. Delegating and distributing server work (client requests) between several threads/workers, managing their states
7. Understanding data structs and state ownership models and separation of concerns between different modules and maintaining a modular flow of a request-response model software

### Current Features:
1. Accepts multiple client connections, multiplexes through them for the workload and parses toy protocol requests
2. Responses of simple commands like `PING` and Key-Value like `GET` and `SET` much like Redis' RESP
3. Basic Error Handling and Error Responses for Invalid or malformed requests
4. Stateless Parser Design (Stateful/Incremental Parser Design to be implemented, to cover for requests data coming in pieces and their current state being maintained by the server )


### Features to Add:
1. Add threads/worker processes to account for concurrency of tasks - *P1*
2. Add I/O multiplexing using Linux's epoll system calls to efficiently manage multiple file descriptors and their I/O - *P1*
3. Add Incremental Parsing - every parse retains state even if the request is incomplete and task is delegated to workers for fulfillment once incrementally the complete request is built - *P2*
4. Keep swapability of modules to allow for configuration of server to respond to requests of more than one protocol (like http, rpc, etc) - *P2*

### This repo exists because:
1. for me to practice low level systems and socket programming
2. to practice and play with protocol level design
3. to practice and implement swappable modules around a input-output flow software styles
4. structure a codebase around parsing/request handling/response protocol flow for future use with local IPC (Inter-Process Communication) based softwares or inter-host communication based softwares
5. learn and concrete the idea of task delegation and distribution with threads/workers and epoll() centric low-level system concepts
