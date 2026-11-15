#include <core/pe2.h>

#include <aya/aya.h>

PE2_EDITOR_LABEL("Body")
PE2_BIND(body, model)
PE2_VALUE(body, symbol, gAyaAkropolisBodyModel)

PE2_EDITOR_LABEL("Hands")
PE2_BIND(hand_left_both, model)
PE2_VALUE(hand_left_both, symbol, gAyaAkropolisHand0Model)

PE2_BIND(hand_right_open, model)
PE2_VALUE(hand_right_open, symbol, gAyaAkropolisFirstPairHand1Model)

PE2_BIND(hand_right_closed, model)
PE2_VALUE(hand_right_closed, symbol, gAyaAkropolisSecondPairHand1Model)

PE2_EDITOR_LABEL("Face")
PE2_BIND(eyes_open, image)
PE2_BIND(eyes_half_closed, image)
PE2_BIND(eyes_closed, image)
PE2_BIND(mouth_rest, image)
PE2_BIND(mouth_alternate, image)

/* Each frame is its pixels, packed 8-bit indices four to a u_long, and an upload list of one copy and its
 * terminator, whose destination playback fills in (aya.h). */
static u_long         _gEyesOpenPixels[]  = PE2_VALUE(eyes_open);
static GpuImageUpload _gEyesOpenUploads[] = {
    { GPU_IMAGE_UPLOAD_COPY, 0, { 0, 0, PE2_VALUE(eyes_open, derive, width_words), PE2_VALUE(eyes_open, derive, height) }, _gEyesOpenPixels },
    { GPU_IMAGE_UPLOAD_END },
};

static u_long         _gEyesHalfClosedPixels[]  = PE2_VALUE(eyes_half_closed);
static GpuImageUpload _gEyesHalfClosedUploads[] = {
    { GPU_IMAGE_UPLOAD_COPY, 0, { 0, 0, PE2_VALUE(eyes_half_closed, derive, width_words), PE2_VALUE(eyes_half_closed, derive, height) }, _gEyesHalfClosedPixels },
    { GPU_IMAGE_UPLOAD_END },
};

static u_long         _gEyesClosedPixels[]  = PE2_VALUE(eyes_closed);
static GpuImageUpload _gEyesClosedUploads[] = {
    { GPU_IMAGE_UPLOAD_COPY, 0, { 0, 0, PE2_VALUE(eyes_closed, derive, width_words), PE2_VALUE(eyes_closed, derive, height) }, _gEyesClosedPixels },
    { GPU_IMAGE_UPLOAD_END },
};

static u_long         _gMouthRestPixels[]  = PE2_VALUE(mouth_rest);
static GpuImageUpload _gMouthRestUploads[] = {
    { GPU_IMAGE_UPLOAD_COPY, 0, { 0, 0, PE2_VALUE(mouth_rest, derive, width_words), PE2_VALUE(mouth_rest, derive, height) }, _gMouthRestPixels },
    { GPU_IMAGE_UPLOAD_END },
};

static u_long         _gMouthOpenPixels[]  = PE2_VALUE(mouth_alternate);
static GpuImageUpload _gMouthOpenUploads[] = {
    { GPU_IMAGE_UPLOAD_COPY, 0, { 0, 0, PE2_VALUE(mouth_alternate, derive, width_words), PE2_VALUE(mouth_alternate, derive, height) }, _gMouthOpenPixels },
    { GPU_IMAGE_UPLOAD_END },
};

GpuImageUpload* gAyaAkropolisEyesRestSequence[]    = { _gEyesOpenUploads, NULL };
GpuImageUpload* gAyaAkropolisEyesClosingSequence[] = { _gEyesOpenUploads, _gEyesHalfClosedUploads, _gEyesClosedUploads, NULL };
GpuImageUpload* gAyaAkropolisEyesOpeningSequence[] = { _gEyesClosedUploads, _gEyesHalfClosedUploads, _gEyesOpenUploads, NULL };
GpuImageUpload* gAyaAkropolisEyesBlinkSequence[]   = {
    _gEyesOpenUploads,
    _gEyesHalfClosedUploads,
    _gEyesClosedUploads,
    _gEyesHalfClosedUploads,
    _gEyesOpenUploads,
    NULL,
};
GpuImageUpload* gAyaAkropolisMouthRestSequence[] = { _gMouthRestUploads, NULL };
GpuImageUpload* gAyaAkropolisMouthOpenSequence[] = { _gMouthOpenUploads, NULL };
