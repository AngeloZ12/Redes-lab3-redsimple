# Laboratorio 3 Redes y Sistemas Distribuidos 2025

## Tarea Analisis:

### Parámetros constantes:
**sim-time-limit:** 200s, **PacketByteSize:** 12500B, **Network.nodeTx.queue.bufferSize:** 2000000, **Network.queue.bufferSize:** 200, **Network.nodeRx.queue.bufferSize** = 200

### Modelo de Colas:
![NodeTx](/Graficos/NodeTx.anf)
![Network](/Graficos/Network.anf)
![NodeRx](/Graficos/NodeRx.anf)

### Caso 1: NodeTx 2 veces más rápido que NodeRx:

#### GenerationInterval = exponential(0.1)
![TxBufferSize](/Graficos/Case1/GenerationInterval0.1/NodeTxQueueBufferSize.svg)
![QBufferSize](/Graficos/Case1/GenerationInterval0.1/NetworkQueueBufferSize.svg)
![RxBufferSize](/Graficos/Case1/GenerationInterval0.1/NodeRxQueueBufferSize.svg)
![RxDroppedPkt](/Graficos/Case1/GenerationInterval0.1/NodeRxQueueDroppedPackets.svg)
![RxDelay](/Graficos/Case1/GenerationInterval0.1/NodeRxSinkDelay.svg)
#### GenerationInterval = exponential(1)
![TxBufferSize](/Graficos/Case1/GenerationInterval1/NodeTxQueueBufferSize.svg)
![QBufferSizeeRx](/Graficos/Case1/GenerationInterval1/NetworkQueueBufferSize.svg)
![RxBufferSize](/Graficos/Case1/GenerationInterval1/NodeRxQueueBufferSize.svg)
![RxDelay](/Graficos/Case1/GenerationInterval1/NodeRxSinkDelay.svg)

### Caso 2: Network lenta:

#### GenerationInterval = exponential(0.1)
![TxBufferSize](/Graficos/Case2/GenerationInterval0.1/NodeTxQueueBufferSize.svg)
![QBufferSize](/Graficos/Case2/GenerationInterval0.1/NetworkQueueBufferSize.svg)
![RxBufferSize](/Graficos/Case2/GenerationInterval0.1/NodeRxQueueBufferSize.svg)
![QDroppedPkt](/Graficos/Case2/GenerationInterval0.1/NetworkQueueDroppedPackets.svg)
![RxDelay](/Graficos/Case2/GenerationInterval0.1/NodeRxSinkDelay.svg)

#### GenerationInterval = exponential(1)
![TxBufferSize](/Graficos/Case2/GenerationInterval1/NodeTxQueueBufferSize.svg)
![QBufferSize](/Graficos/Case2/GenerationInterval1/NetworkQueueBufferSize.svg)
![RxBufferSize](/Graficos/Case2/GenerationInterval1/NodeRxQueueBufferSize.svg)
![RxDelay](/Graficos/Case2/GenerationInterval1/NodeRxSinkDelay.svg)