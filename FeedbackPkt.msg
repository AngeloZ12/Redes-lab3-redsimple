packet FeedbackPkt 
{
    bool bufferQueueFull = false;
    bool bufferRxFull = false;
    int remainingBuffer;
    bool ack = false;
    bool overUmbral=false;
	
}