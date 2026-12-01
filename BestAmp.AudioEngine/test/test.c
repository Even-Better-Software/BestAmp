#include <stdio.h>
#include <assert.h>
#include <ba_dsp.h>
#include <ba_amp.h>
#include <stdio.h>
#include <ba_tcp_messages.h>

void test_dsp_init() {
    biQuadFilter_t bf = {0};
    biQuadFilter_init(&bf);

    float data[3][2] = {{0, 0}, {1, 1}, {2.5, 2.5}};
    for (int i = 0; i < 3; i++) {
        float result = biQuadFilter_process(&bf, data[i][0]);
        assert(result == data[i][1]);        
    }
}

void test_dsp_high_shelf() {
    biQuadFilter_t bf = {0};
    biQuadFilter_init(&bf);

    biQuadFilter_highShelf(&bf, 40, 1, 0);

    assert(bf.a0 == 2);
    assert(bf.a1 == -2);
    assert(bf.a2 == 1);
    assert(bf.b0 == 100);
    assert(bf.b1 == -200);
    assert(bf.b2 == 100);
}

void test_dsp_low_shelf() {
    biQuadFilter_t bf = {0};
    biQuadFilter_init(&bf);

    biQuadFilter_lowShelf(&bf, 40, 1, 0);

    assert(bf.a0 == 20);
    assert(bf.a1 == -2);
    assert(bf.a2 == 1);
    assert(bf.b0 == 1);
    assert(bf.b1 == -2);
    assert(bf.b2 == 1);
}

void test_dsp_process() {
    biQuadFilter_t bf = {0};
    biQuadFilter_init(&bf);

    biQuadFilter_highShelf(&bf, 40, 1, 0);

    float data[3][2] = {{0, 0}, {1, 100}, {2.5, 250}};
    for (int i = 0; i < 3; i++) {
        float result = biQuadFilter_process(&bf, data[i][0]);
        printf("%f\n", result);
        assert(result == data[i][1]);        
    }
}

void test_amp_lower_clamp() {
    ampValues_t amp = { 0 };

    setAmpGain(&amp, -1);
    assert(amp.gain == 0);
    setAmpBass(&amp, -1);
    assert(amp.bass == 0);
    setAmpTreble(&amp, -1);
    assert(amp.treble == 0);
    setAmpPower(&amp, -1);
    assert(amp.power == 0);
} 

void test_amp_upper_clamp() {
    ampValues_t amp = { 0 };

    setAmpGain(&amp, 11);
    assert(amp.gain == 10);
    setAmpBass(&amp, 11);
    assert(amp.bass == 10);
    setAmpTreble(&amp, 11);
    assert(amp.treble == 10);
    setAmpPower(&amp, 11);
    assert(amp.power == 10);
}

void test_header_parse_good() {
    message_t msg = { 0 };

    char buf[8];
    memset(&buf, 0, sizeof(buf));


    int t1 = htonl(UPDATE_PREFS);
    int t2 = htonl(10);

    memcpy(&buf[0], &t1, 4);
    memcpy(&buf[4], &t2, 4);

    int r = parseMessage(&msg, buf);

    assert(r == 0);

    assert(msg.type == UPDATE_PREFS);
    assert(msg.length == 10);
}

void test_header_parse_bad() {
    message_t msg = { 0 };

    char buf[8];
    memset(&buf, 0, sizeof(buf));

    int t1 = htonl(10000);
    int t2 = htonl(10);

    memcpy(&buf[0], &t1, 4);
    memcpy(&buf[4], &t2, 4);

    int r = parseMessage(&msg, buf);

    assert(r < 0);
}


int main(int argc, char **argv) {
    (void)argc;
    (void)argv;

    test_dsp_init();
    test_dsp_high_shelf();
    test_dsp_low_shelf();
    test_dsp_process();

    test_amp_lower_clamp();
    test_amp_upper_clamp();

    test_header_parse_good();
    test_header_parse_bad();

    printf("All tests passed!\n");
    
    return 0;
}

