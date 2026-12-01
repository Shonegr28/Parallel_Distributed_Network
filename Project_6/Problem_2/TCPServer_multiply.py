# Code ownner Shone George Kutty Renjan'
# lecture slides from Module 5 Chapter 2 Section 2 to help with the code  except for the taking product
# Super easy and straightforward code.

from socket import *

# Create a TCP welcoming socket
welcomeSocket = socket(AF_INET, SOCK_STREAM)

# Bind it to the local IP and port
serverIP = '127.0.0.1'
serverPort = 12345
serverAddress = (serverIP, serverPort)
welcomeSocket.bind(serverAddress)

# Welcome socket begins listening for incoming TCP requests
welcomeSocket.listen(1)

print('The server is ready to receive')

while True:
    # Server waits on accept() for incoming requests
    connectionSocket, clientAddress = welcomeSocket.accept()
    clientIP, clientPort = clientAddress

    # Receive a byte string from the connection socket
    messageBytes = connectionSocket.recv(1024)
    message = messageBytes.decode("utf-8")

    print(f'Message received from client = {message}')

    try:
        numbers = message.split(',')
        product = 1.0

        for number in numbers:
            product = product * float(number.strip())

        if product.is_integer():
            modifiedMessage = str(int(product))
        else:
            modifiedMessage = str(product)

    except:
        modifiedMessage = 'Invalid input'

    # Send a byte string to the connection socket
    connectionSocket.send(modifiedMessage.encode("utf-8"))
    print(f'Message sent to client = {modifiedMessage}')

    # Close the connection socket to this client
    connectionSocket.close()