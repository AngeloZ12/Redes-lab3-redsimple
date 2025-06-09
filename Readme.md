# Laboratorio 3 Redes y Sistemas Distribuidos 2025

## Indice
- [Introduccion](#introduccion)
- [Tarea Analisis](#tarea-analisis)
   - [Caso 1](#caso-1)
   - [Caso 2](#caso-2)
   - [Conclusion parte 1](#conclusion-parte-1)
- [Tarea Diseño](#tarea-diseño)
   - [Caso 1](#caso-1-p2)
   - [Caso 2](#caso-2-p2)
   - [Conclusion parte 2](#conclusion-parte-2)
- [Carga Ofrecida vs Carga Útil](#carga-ofrecida-vs-carga-util)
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


### Caso 1: 
```
NodeTx 2 veces más rápido que NodeRx

○ NodeTx a Queue: datarate = 1 Mbps y delay = 100 us

○ Queue a NodeRx: datarate = 1 Mbps y delay = 100 us

○ Queue a Sink: datarate = 0.5 Mbps
```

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

### Caso 2: 
```
Network lenta
○ NodeTx a Queue: datarate = 1 Mbps y delay = 100 us

○ Queue a NodeRx: datarate = 0.5 Mbps y delay = 100 us

○ Queue a Sink: datarate = 1 Mbps
```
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

### Conclusion Parte 1:
Tanto en el caso 1 (Emisor mas rápido que Receptor) como en el caso 2 (Red lenta) hay problemas en la recepcion de paquetes, la diferencia radica en dónde se encuentra el mismo. Si observamos el caso 1, el problema está en el receptor; para el caso 2, éste se encuentra en la red.

Ahora bien, ¿Cómo puede hacer la capa de transporte, que no conoce los detalles de la red, para eludir o al menos disminuir estas demoras?

Cuando estamos frente al problema del caso 1 hablamos de un problema de control de flujo, para evitar esto, el emisor debe adecuar su flujo, es decir la cantidad de paquetes que envía, a la capacidad del receptor.

Cuando tenemos el problema del caso 2, estamos hablando de un problema de control de congestión, para mejorar esta situación, el emisor tiene que acomodar su tasa de envió de paquetes a la situación de la red, enviando cargas grandes cuando esta vaya bien o disminuyendo las cargas con la motivación de descongestionar la red.

## Tarea Diseño

![TransportTx](Graficos/parte2/nodeTxParte2.png)
![NetworkP2](Graficos/parte2/networkParte2.png)
![TransportRx](Graficos/parte2/nodeRxParte2.png)


### Introduccion 
En la parte dos de este laboratorio, la tarea fue implementar un algoritmo de control de flujo y congestion para evitar la perdida de datos por la saturacion de los buffers. En esta parte del laboratorio, nos quedamos con el caso en el que GenerationInterval=exponential(0.1) ya que cuando este valor es 1, los problemas de control de flujo y congestion no son significantes.

| _Implementacion del Algoritmo_  | |
| ------------ | ------------- |
|![FeedbackPkt](/Graficos/parte2/FeedbackPkt.png)|Para la implementacion de nuestro algoritmo; primero debimos implementar una queue alternativa "queue1" por donde el receptor es capaz de comunicarse con el emisor. El tipo de paquete que se envia desde el receptor al emisor, es uno de control; a este tipo de paquete nosotros lo definimos como "FeedbackPkt(Paquete de Feedback)" con los campos que se ven en la imagen. La idea de los campos del mensaje Feedback es que de esta manera podemos mantener al emisor actualizado de problemas de control de flujo y congestion.||
|




### _Descripcion de la implementacion_
- **Para manejar la congestion en el receptor**; tuvimos en cuenta el tamaño total de buffer del receptro, para asi establecer un umbral que sea el 97% del mismo, de manera que cuando se excede este valor, se le avisa al emisor mediante un FeedbackPkt con la flag de OverUmbral en true. De esta manera el emisor regula la transferencia de datos mediante una variable llamada rateRegulator evitando asi que el buffer se llene. En el caso que se llene, se le avisa al emisor y este tiene un timeout para dejar que el buffer del receptor se descongestione. Los FeedbackPkt se crean y se encolan en el receptor, una vez creados, se setean sus valores cada vez que encolo un paquete en el buffer del Sink. En las siguientes fotos podemos observar la implementacion de lo mencionado. 
- **Para manejar la congestion en la red** Otro factor a tener en cuenta sobre nuestro algoritmo, es que cada vez que el emisor envia un paquete, se guarda el ID del paquete en un buffer de IDs; luego el receptor setea el campo de FeedbackPkt idAfk con el ID del paquete que recibio, de esta manera, por la forma en la que tenemos implementado el algoritmo, donde por cada paquete enviado al receptor, hay un FeedBackPkt al emisor; el emisor siempre va a esperar recibir el ID que esta en la cabeza de los buffers de IDs. Entonces cuando recibimos un ID distinto al esperado podemos deducir que el paquete se perdio en la red y hay que gestionar la congestion en la red. Cuando sucede esto regulamos la transferencia de datos del emisor mediante rateRegulator para que le permita a la red descongestionarse, luego,  para que puedan coordinarse de nuevo los IDs, itero en el buffer de IDs hasta encontrar el "obtenido" y dropeo el resto.

- **Fallas en el algoritmo :**

   - La gran falla del algoritmo es que si bien reduce la perdida de paquetes, los paquetes perdidos nunca se pueden recuperar ya que no implementamos retransmision de paquetes, y nuestro algoritmo siempre pierde paquetes. Esto se debe sobre todo a porque cuando hay congestion en la red, nuestro algoritmo se entera una vez que difieren los IDs, al no tener una forma de retransmitir nunca se pueden recuperar esos paquetes perdidos en la red. 


- **Fortalezas del algoritmo:**
   - La mayor fortaleza del algortimo, es la auto-regulacion de la transferencia de datos segun el estado de la red. Es muy valioso que se ajuste, aumentando el tiempo de transferencia cuando la red esta congestionada y una vez que reconoce que se a descongestionado reduciendolo otra vez. Esto lo logra hacer mediante la variable reguladora **_rateRegulator_** que es incrementada en caso de que el buffer este lleno o se supere el umbral y decrementada cuando se detecta que estamos debajo del umbral para incrementar de estar manera la transferencia de datos; **_rateRegulator_** logra regular la transferencia de datos ya que al planificar el envio del paquete, multiplicamos esta variable por _serviceTime_ y luego sumamos ese valor al serviceTime original, por lo tanto, mientras mas grande sea el **_rateRegulator_**, mayor sera el tiempo en el que un paquete sea planificado y enviado por la red.
  





| _Imagenes de  la implementacion_  | |
| ------------ | ------------- | 
|_Implementacion en el Receptor_|![Implementacion](/Graficos/parte2/implementacionRx.png)|
|Implementacion en el Transmisor| ![!Implementacion](/Graficos/parte2/implementacionTx.png)||






### Caso 1 p2: 
```
NodeTx 2 veces más rápido que NodeRx
```

| **Analisis General** | |
| ------------ | ------------- |
|![bufferQueue](/Graficos/parte2/bufferqueueCaso1.svg)|Al igual que en la primera parte del laboratorio, el tamaño del bufer de la red se mantiene constante debido a que entran y salen paquetes a la misma velocidad (1Mbps), como el buffer nunca se llena no hay droppeo de paquetes en esta sección.|
|![bufferSizeinNetworkRx](/Graficos/parte2/ChartBufferRx(caso1).svg)|A los 40 segundos, aproximadamente, llega al maximo posible, nunca llenando el buffer, oscilando alrededor del 90% de la capacidad total, esto es por el uso del umbral en el algoritmo implementado.|
|![BufferTx](Graficos/parte2/BufferTxCaso1(bien).svg)|n el buffer del emisor podemos observar que aproximadamente al segundo 42 comienza a incrementar la cantidad de packetes en cola, esto va en consonancia con el buffer de recepetor que en ese tiempo es cuando le notifica al emisor que esta llegando al límite por lo que el emisor comienza a disminuir la velocidad de envio de paquetes, causa del aumento de su buffer.|

| **Nuestro algorimo con la congestion en el receptor** | |
| ------------ | ------------- |
||

| **Conclusion Caso1** | |
| ------------ | ------------- |
|En este *caso 1*, donde la queue del receptor es mas lenta pudimos implementar un control de flujo y de congestion mediante a un unico cambio en la red, nunca dejando que esta cola se llene... Para asi nunca perder paquete |



### Caso 2 p2: 

| **Nuestro algorimo con la congestion en la red** | |
| ------------ | ------------- |
|Pudimos implementar un control de congestion dentro de la queue de la red, sin acceder a la misma... Esta implementacion consiste en devolver el Ack(id) del paquete que esperamos para asi saber cuando se empezaron a perder paquetes en la red; y en ese momento disminuir drasticamente el envio de paquetes (seg 85). Luego de que se descongestiona la cola de la red, se vuelve a enviar paquetes a toda velocidad hasta que se vuelven a perder (para asi no perder mucha eficiencia).|


| **Analisis General** | |
| ------------ | ------------- |
|![queuebuffersize](Graficos/parte2/queueBuffersizecaso2.svg)| Podemos observar en este grafico que en la cola de la red, una vez que el receptor recibe que se perdieron paquetes en la red, se deja de enviar datos a toda velocidad para no perder tantos paquetes... Una vez que se libera la cola se empeiezan a enviar nuevamente paquetes mas rapido hasta que se vuelve a saturar nuevamente.|
|![bufferRx](Graficos/parte2/bufferSizenodeRxcaso2.svg)| Al igual que en la parte 1, en este caso como el cuello de botella se encuentra en la red, el receptor no sufre saturacion. como se puede ver en el grafico que se mantie|
|![bufferTx](Graficos/parte2/bufferSizenodeTXcaso2.svg)|Por otro lado, el buffer del emisor, podemos encontrar un pico gigantesco en el seg 85 de la ejecucion (momento en el que se satura el buffer de la red). Pues, se disminuye el envio de paquetes a la red y se empiezan a acumular en este buffer|

| **Conclusion Caso2** | |
| ------------ | ------------- |
|Pudimos implementar un control de congestion en el cual se perdian menos paquetes, pero si se perdia muchisima eficiencia. Por cuestiones practicas, decicimos dejar la implementacion en que se pierden mas paquetes pero se gana mas eficiencia, ya que la diferencia era infima.|

## Carga Ofrecida vs Carga Útil:

| **Carga Ofrecida vs Carga Útil Caso 1** | **Carga Ofrecida vs Carga Útil Caso 2** |
| ------------ | ------------- |
| ![COvdCUCase1](/Graficos/CargaOfrecidaVsCargaUtilCaso1.png) | ![COvdCUCase2](/Graficos/CargaOfrecidaVsCargaUtilCaso2.png)|

Mediante esta métrica podemos observar la eficiencia del sistema frente a carga creciente.
Ambos gráficos muestran una comparativa entre el sistema base y el sistema final (con el algoritmo implementado) el de la izquierda corresponde al caso 1 (NodeTx 2 veces más rápido que NodeRx) y el de la derecha corresponde al caso 2 (Network Lenta). El eje X muestra la cantidad de paquetes ENVIADOS por segundo mientras que el eje Y representa la cantidad de paquetes RECIBIDOS por segundo.
Si bien los gráficos muestran un rendimiento similar entre ambos códigos, el análisis de los paquetes que se descartan (que no se muestra en este apartado), revela que el código final maneja la misma carga útil con menor pérdida. Esto indica una mayor eficiencia en la gestión de la carga, especialmente bajo condiciones de alta demanda. Por lo tanto, aunque visualmente ambas curvas lucen similares, el código final ofrece una mejor calidad de servicio al reducir la pérdida de paquetes.

## Conclusion Laboratorio:
En este laboratorio analizamos los diferentes estados de una network, con problemas de control de flujo y de congestion (caso 1 y caso 2 respectivamente). Luego implementamos un protocolo de control, uno de los tantos vistos en la parte teorica de esta materia, para los diferentes problemas que presentaban los casos evitando la perdida de datos y brindando confiabilidad.
