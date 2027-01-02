/*
 * -------------------------------------------------------------------
 * CircuitSetup.us Time Circuits Display
 * (C) 2022-2027 Thomas Winischhofer (A10001986)
 * https://github.com/realA10001986/Time-Circuits-Display
 * https://tcd.out-a-ti.me
 * This code was written without the use of artificial intelligence.
 *
 * Audio lib extensions
 *
 * -------------------------------------------------------------------
 * License: Modified MIT NON-AI
 * 
 * Permission is hereby granted, free of charge, to any person or entity
 * obtaining copy of this software and associated documentation files 
 * (the "Software"), to deal in the Software without restriction, including 
 * without limitation the rights to use, copy, modify, merge, publish, 
 * distribute, sublicense, and/or sell copies of the Software, and to 
 * permit persons to whom the Software is furnished to do so, subject to 
 * the following conditions:
 *
 * 1. The above copyright notice and this permission notice in its entirety 
 *    shall be included in all copies or substantial portions of the Software.
 *
 * 2. Links inside the Software pointing to the original source must not be
 *    changed or removed.
 *
 * 3. The Software and any modifications made to it may not be used for the
 *    purpose of training or improving machine learning algorithms, including
 *    but not limited to artificial intelligence, natural language processing, 
 *    or data mining. This condition applies to any derivatives, modifications, 
 *    or updates based on the Software code. Any usage of the Software in an 
 *    AI-training dataset is considered a breach of this License.
 *
 * 4. The Software may not be included in any dataset used for training or
 *    improving machine learning algorithms, including but not limited to 
 *    artificial intelligence, natural language processing, or data mining.
 *
 * 5. Any person or organization found to be in violation of these restrictions
 *    will be subject to legal action and may be held liable for any damages
 *    resulting from such use.
 * 
 * 6. THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS
 *    OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF 
 *    MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. 
 *    IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY 
 *    CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, 
 *    TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE 
 *    SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
 */

#ifndef _TC_AUDIO_LIB_H
#define _TC_AUDIO_LIB_H

#include "src/ESP8266Audio/AudioFileSource.h"
#include "src/ESP8266Audio/AudioGeneratorWAV.h"
#include "src/SD/SD-new.h"
#include <LittleFS.h>

/*
 * Extensions for AudioFileSource
 */

class AudioFileSourceLoop : public AudioFileSource
{
    public:
        AudioFileSourceLoop() { maxSegs = 5; };
        ~AudioFileSourceLoop();
        
        virtual bool open(const char *filename) = 0;
        bool open_c(const char *filename, const int16_t *segs);
        uint32_t read(void *data, uint32_t len) override;
        bool seek(int32_t pos, int dir) override;
        bool close() override                    { if(toc) { free(toc); toc = NULL; } f.close(); return true; }
        bool isOpen() override                   { return f ? true : false; }
        uint32_t getSize() override              { return f ? f.size() : 0; }
        uint32_t getPos() override               { return f ? ((ftype == 2) ? (csegOLen - csegLen) : f.position()) : 0; }
        void setStartPos(int32_t newStartPos)    { startPos = newStartPos; }
        void setPlayLoop(bool playLoop)          { doPlayLoop = playLoop; }
        void setEndPos(int32_t newEndPos)        { endPos = newEndPos; }
        uint32_t (*c)(uint8_t *, uint32_t, uint32_t) = NULL;

    protected:
        File    f;
        int32_t startPos = 0, endPos = 0;
        bool    doPlayLoop = false;
        int     ftype = 0;
    
    private:
        bool     seekNext();
        uint32_t c_read(uint8_t *buf, uint32_t len);
    
        int32_t        *toc = NULL;
        int            segIdx = 0, segOIdx = 0;
        uint32_t       csegLen = 0, csegOLen = 0;
        uint32_t       maxSegs = 0;
};

class AudioFileSourceSDLoop : public AudioFileSourceLoop
{
    public:
        AudioFileSourceSDLoop();
        //AudioFileSourceSDLoop(const char *filename);
        
        bool open(const char *filename) override;
};

class AudioFileSourceFSLoop : public AudioFileSourceLoop
{
    public:
        AudioFileSourceFSLoop();
        //AudioFileSourceFSLoop(const char *filename);
        
        bool open(const char *filename) override;
};

/*
 * Extensions for AudioGeneratorWAV
 */

class AudioGeneratorWAVP : public AudioGeneratorWAV
{
    public:
        bool beginQuick(AudioFileSource *source, AudioOutput *output, int chnls, uint32_t sr, uint32_t stPos, uint32_t slen);
};

#endif
