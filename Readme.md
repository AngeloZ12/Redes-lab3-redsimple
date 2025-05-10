# Laboratorio 3 Redes y Sistemas Distribuidos 2025

## Indice
- [Introduccion](#introduccion)
- [Tarea Analisis](#tarea-analisis)
- [Tarea desarrollo](#tarea-desarrollo)
- [Conclusion Final](#conclusion-final)


### Introduccion:
En este trabajo estaremos utilizando la aplicacion Omnet++, para hacer un analisis de distintos modelos de red en los cuales encontraremos varios casos de estudio se abordará el análisis del tráfico de red bajo condiciones específicas, como tasas de datos acotadas y tamaños de buffer limitados, lo cual permite evaluar el comportamiento de los sistemas en situaciones de estrés o congestión.  
Este ensayo consiste en comprender y diseñar soluciones (en modelos de mucha menor escala) para los problemas que ocurren en las redes que mas utilizamos en nuestro dia a dia...   
Tenemos dos partes para este trabajo, **Tarea de Analisis** y **Tarea de desarollo** que seran desarrolladas respectivamente:


## Tarea Analisis:

### Introduccion:
En esta primera tarea de analisis, vamos a estudiar el tráfico de red bajo tasas de datos acotadas y tamaño de buffers limitados. Utilizamos Omnet++ para correr diversas simulaciones de transferencias de paquetes en dos contextos diferentes.  
Realizaremos este analisis utilizando diversas graficas con los resultados de estas simulaciones (toda esta informacion se puede exportar de manera muy sencilla desde la aplicacion).

### Modelo de Colas utilizado:
![NodeTx](/Graficos/NodeTx.anf)
![Network](/Graficos/Network.anf)
![NodeRx](/Graficos/NodeRx.anf)

### Parámetros constantes (contexto):
**sim-time-limit** = 200s

**PacketByteSize** = 12500B
 
**Network.nodeTx.queue.bufferSize** = 2000000

**Network.queue.bufferSize** = 200

**Network.nodeRx.queue.bufferSize** = 200


### Caso 1: NodeTx 2 veces más rápido que NodeRx:

○ NodeTx a Queue: datarate = 1 Mbps y delay = 100 us

○ Queue a NodeRx: datarate = 1 Mbps y delay = 100 us

○ Queue a Sink: datarate = 0.5 Mbps

#### GenerationInterval = exponential(0.1)
![TxBufferSize](/Graficos/Case1/GenerationInterval0.1/NodeTxQueueBufferSize.svg)
El tamaño del bufer del emisor varía entre 0 y 33 paquetes.

![QBufferSize](/Graficos/Case1/GenerationInterval0.1/NetworkQueueBufferSize.svg)
El tamano del bufer de la red se mantiene constante debido a que entran y salen paquetes a la misma velocidad (1Mbps), cabe mencionar que como el bufer nunca se llena no hay droppeo de paquetes en esta sección.

![RxBufferSize](/Graficos/Case1/GenerationInterval0.1/NodeRxQueueBufferSize.svg)
El bufer del receptor se llena aproximadamente a los 42 seg. de la simulación.

![RxDroppedPkt](/Graficos/Case1/GenerationInterval0.1/NodeRxQueueDroppedPackets.svg)
En coincidencia con el grafico anterior se observa que a partir de que se llena el buffer del receptor se comienzan a descartar paquetes.

![RxDelay](/Graficos/Case1/GenerationInterval0.1/NodeRxSinkDelay.svg)
Con respecto a la demora se observa que incrementa con una tendencia lineal hasta el segundo 83 aproximadamente, en coincidencia con los graficos anteriores a medida que el bufer del receptor se va llenando cada nuevo paquete tiene que esperar mas tiempo para ser procesado. Aproximadamente a los 42 segundos se llena el bufer del receptor, por lo que a partir de ese momento la demora estará dada por lo que demoren los paquetes que llegaron a entrar al bufer, esta demora va en incremento hasta el segundo 83 aproximadamente, lo cual marca el máximo tiempo que puede esperar un paquete en nuestra red (más de 40 seg.), notar que como al receptor le llegan paquetes al doble de la velocidad a la que los desencola, el tiempo en que la demora alcanza su tope es relativamente el doble de lo que demora el bufer del receptor en llenarse.


![GestionPaquete](/Graficos/Case1/GenerationInterval0.1/GestionDePaquetes.png)

Se observa que no hay congestion en la red, ya que hay 11 paquetes en viaje solamente, se puede ver que el problema se halla en el receptor, su buffer se muestra lleno al finalizar la simulacion dando a entender que los paquetes fueron dropeados aquí y no antes.

#### GenerationInterval = exponential(1)
![TxBufferSize](/Graficos/Case1/GenerationInterval1/NodeTxQueueBufferSize.svg)
En este caso como hay un generation interval en promedio 10 veces mayor, los paquetes se generan de manera mas espaciada, y por lo tanto el buffer del emisor tiene tiempo para desencolar los packetes antes de que le llegue uno nuevo, solo en un momento el buffer llega a tener 2 paquetes pero esto no le afecta y rapidamente vuelve a bajar a 1.

![QBufferSizeeRx](/Graficos/Case1/GenerationInterval1/NetworkQueueBufferSize.svg)
Al igual que en el caso anterior variar el generation interval no afecta a la network queue, que se mantiene constante debido a que entran y salen paquetes a la misma velocidad (1Mbps).

![RxBufferSize](/Graficos/Case1/GenerationInterval1/NodeRxQueueBufferSize.svg)
Como en este caso el generation interval es mayor que lo que demora la cola, el tamaño del búfer no regista un tamaño distinto de 1 y por ende no dropea paquetes. 

![RxDelay](/Graficos/Case1/GenerationInterval1/NodeRxSinkDelay.svg)
En este caso la demora se mantiene la mayor parte del tiempo en 0.4 aproximadamente. Notar que la máxima demora se corresponde al momento en el que el búfer del emisor estuvo con tamaño 2.

### Caso 2: Network lenta:
○ NodeTx a Queue: datarate = 1 Mbps y delay = 100 us

○ Queue a NodeRx: datarate = 0.5 Mbps y delay = 100 us

○ Queue a Sink: datarate = 1 Mbps

#### GenerationInterval = exponential(0.1)
![TxBufferSize](/Graficos/Case2/GenerationInterval0.1/NodeTxQueueBufferSize.svg)
Se observa un comportamiento similar al caso 1 en el buffer emisor debido a que no se modifica ningun parametro del nodo emisor.

![QBufferSize](/Graficos/Case2/GenerationInterval0.1/NetworkQueueBufferSize.svg)
Aqui como el ancho de banda de la red es menor al del emisor, se produce un problema de congestion de la red, es decir, aproximadamente a los 42 segundos se llena el buffer de la queue de la red como vemos en la imagen; Una vez que llega al punto en que se llena completamente se mantiene constante hasta el final de la simulacion.

![QDroppedPkt](/Graficos/Case2/GenerationInterval0.1/NetworkQueueDroppedPackets.svg)
 En coincidencia con el grafico anterior se observa que a partir de que se llena el buffer del receptor se empiezan a descartar los siguientes paquetes provenientes del emisor hasta que se libere lugar en la cola.

![RxBufferSize](/Graficos/Case2/GenerationInterval0.1/NodeRxQueueBufferSize.svg)
Como el bufer del receptor desencola mas rápido de lo que le llegan los paquetes practicamente no tiene uso, nunca va a tener mas de 1 paquete a la vez y por lo tanto no dropea paquetes.

![RxDelay](/Graficos/Case2/GenerationInterval0.1/NodeRxSinkDelay.svg)
Con respecto a la demora se observa que incrementa con una tendencia lineal hasta el segundo 83 aproximadamente(al igual que en el caso 1), pero en este caso no es porque el bufer del receptor se va llenando con cada nuevo paquete sino porque tardan en llegarle los paquetes desde la red. Aproximadamente a los 42 segundos se llena el bufer de la red, por lo que a partir de ese momento la demora estará dada por lo que demoren los paquetes que llegaron a entrar al bufer. Es el mismo fenomeno pero en vez de saturarse el buffer del receptor lo que se congestiona es la red.

![GestionPaquete](/Graficos/Case2/GenerationInterval0.1/GestionDePaquetes.png)

La gran diferencia con el caso 1 se puede observar en que el bufer del receptor termina en 1 mientras que los paquetes en viaje aumentaron considerablemente, lo que indica que probablemente que hay congestion en la red y que esta sea la razón de los paquetes dropeados.

#### GenerationInterval = exponential(1)
![TxBufferSize](/Graficos/Case2/GenerationInterval1/NodeTxQueueBufferSize.svg)
En este punto no se nota ninguna diferencia con el caso 1 ya que en nada cambia. El generation interval es mas grande por lo que el bufer tiene tiempo para desencolar los paquetes antes de que le lleguen nuevos, salvo el caso donde se llegan a encolar 2 paquetes.
![QBufferSize](/Graficos/Case2/GenerationInterval1/NetworkQueueBufferSize.svg)
Con un intervalo de generación más alto, ahora la cola de la red no se llena. Basicamente sucede el mismo fenómeno que en la cola del emisor en el caso 1 para un intervalo de generación grande; este no afecta al tamaño del búfer de red.

![RxBufferSize](/Graficos/Case2/GenerationInterval1/NodeRxQueueBufferSize.svg)
Aquí se observa que modificar el generation interval no modifica funcionamiento del bufer del emisor, mas aún en este caso podrá desencolar paquetes antes de que le llegue uno nuevo.

![RxDelay](/Graficos/Case2/GenerationInterval1/NodeRxSinkDelay.svg)
No se observan cambios significativos con respecto al caso 1, cuando el generation interval es mayor. El delay se mantiene en 0.4 la mayor parte del tiempo. Cabe aclarar solamente que este retrazo no proviene del receptor sino de la red.