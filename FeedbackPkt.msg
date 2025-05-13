packet FeedbackPkt 
{
    bool bufferQueueFull = false;
    bool bufferRxFull = false;
    int remainingBuffer;
    int idAck ;
    bool overUmbral=false;
	
}