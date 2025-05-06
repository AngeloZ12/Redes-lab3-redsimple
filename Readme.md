# Laboratorio 3 Redes y Sistemas Distribuidos 2025

## Tarea Analisis:

### Parámetros constantes:
**sim-time-limit:** 200s, **PacketByteSize:** 12500B, **Network.nodeTx.queue.bufferSize:** 2000000, **Network.queue.bufferSize:** 200, **Network.nodeRx.queue.bufferSize** = 200

### Modelo de Colas:
![Network](/Graficos/NodeTx.anf)
![Network](/Graficos/Network.anf)
![Network](/Graficos/NodeRx.anf)

### Caso 1: NodeTx 2 veces más rápido que el emisor:

#### GenerationInterval = exponential(0.1)
