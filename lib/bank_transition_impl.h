// Foreground transition control; audio-core preparation keeps the current bank
// active until the target is published on an eighth-note boundary.
#ifndef BANK_TRANSITION_IMPL_H
#define BANK_TRANSITION_IMPL_H
static struct {
    uint8_t bank, sample;
    uint32_t started;
    bool owned;
} bank_job;

static void bank_state(unsigned state) {
    metadata_status.state=state;
    atomic_store_explicit(&bank_transition_state,state,memory_order_release);
}

static void bank_finish(bool success) {
    uint32_t duration=time_us_32()-bank_job.started;
    metadata_status.transition_us=duration;
    if(duration>metadata_status.maximum_transition_us)
        metadata_status.maximum_transition_us=duration;
    if(success) {
        audio_was_muted=false;
        do_open_file_ready=false;
        metadata_status.last_error=META_OK;
    }
    atomic_store_explicit(&audio_media_recovery,0,memory_order_release);
    bank_state(BANK_IDLE);
    if(bank_job.owned) {
        bank_job.owned=false;
        audio_media_release();
    }
}

static bool bank_cancel_prepare(void) {
    if(!audio_media_acquire())return false;
    metadata_load_cancel();
    audio_file_cancel_bank_prepare();
    audio_media_release();
    return true;
}

static bool bank_start_prepare(unsigned bank,unsigned sample) {
    memset(&bank_job,0,sizeof bank_job);
    bank_job.bank=bank;
    bank_job.sample=sample;
    bank_job.started=time_us_32();
    if(!metadata_load_begin(bank,bank_job.started)) {
        metadata_load_cancel();
        return false;
    }
    bank_state(BANK_LOADING);
    return true;
}

static void bank_transition_service(void) {
    uint32_t free_heap=getFreeHeap();
    if(free_heap<metadata_status.minimum_free_heap)
        metadata_status.minimum_free_heap=free_heap;

    unsigned state=atomic_load_explicit(&bank_transition_state,memory_order_acquire);
    if(fil_current_change) {
        if(metadata_selection_valid(sel_bank_next,0))
            sel_sample_next%=banks[sel_bank_next]->num_samples;
        else fil_current_change=false;
    }
    bool request=fil_current_change &&
        metadata_selection_valid(sel_bank_next,sel_sample_next);

    if(state==BANK_IDLE) {
        if(!request || (sel_bank_next==sel_bank_cur &&
                        metadata_ready(sel_bank_cur) && fil_is_open))
            return;
        fil_current_change=false;
        if(!bank_start_prepare(sel_bank_next,sel_sample_next)) {
            metadata_status.last_error=META_MEMORY;
            bank_state(BANK_ERROR);
        }
        return;
    }

    // Audio-core preparation must finish before foreground cancellation can
    // close its files or discard the staging arena.
    if(state==BANK_LOADING && request &&
       (sel_bank_next!=bank_job.bank || sel_sample_next!=bank_job.sample))
        return;
    if(request && (sel_bank_next!=bank_job.bank ||
                   sel_sample_next!=bank_job.sample)) {
        if(!bank_cancel_prepare())return;
        fil_current_change=false;
        if(!bank_start_prepare(sel_bank_next,sel_sample_next)) {
            metadata_status.last_error=META_MEMORY;
            bank_state(BANK_ERROR);
        }
        return;
    }
    if(request)fil_current_change=false;

    if(state==BANK_ERROR) {
        if(!audio_media_acquire())return;
        bank_job.owned=true;
        metadata_load_cancel();
        audio_file_cancel_bank_prepare();
        bank_job.owned=false;
        audio_media_release();
        if(sel_bank_next==bank_job.bank&&sel_sample_next==bank_job.sample) {
            sel_bank_next=sel_bank_cur;
            sel_sample_next=sel_sample_cur;
        }
        bank_state(BANK_IDLE);
        return;
    }
    if(state==BANK_LOADING) {
        return;
    }
    if(state==BANK_COMMITTING) {
        if(!audio_media_acquire())return;
        bank_job.owned=true;
        if(!playback_stopped &&
           (bpm_timer_counter<0 ||
            bpm_timer_counter%PAD_GRID_8TH_TICKS!=0)) {
            bank_job.owned=false;
            audio_media_release();
            return;
        }

        uint8_t previous_bank=sel_bank_cur,previous_sample=sel_sample_cur;
        char previous_name[32];
        format_sample_filename(previous_name,previous_bank,previous_sample,
                               audio_variant*2);
        char next_name[32];
        format_sample_filename(next_name,bank_job.bank,bank_job.sample,
                               audio_variant*2);
        if(audio_file_adopt_bank_prepare(next_name)!=FR_OK) {
            metadata_status.last_error=META_AUDIO;
            if(!fil_is_open && audio_file_open(previous_name)!=FR_OK)
                metadata_status.last_error=META_AUDIO;
            bank_state(BANK_ERROR);
            bank_job.owned=false;
            audio_media_release();
            return;
        }

        metadata_publish();
        sel_bank_cur=bank_job.bank;
        sel_sample_cur=bank_job.sample;
        SampleInfo *next=banks[sel_bank_cur]->sample[sel_sample_cur].snd[0];
        if(next && next->slice_num)
            next->slice_current=(unsigned)beat_current%next->slice_num;
        bank_finish(true);
    }
}

// Called by the audio callback after it has queued playback. The bounded
// metadata read and target-file open therefore never withhold an audio block.
static void bank_transition_audio_prepare(void) {
    if(atomic_load_explicit(&bank_transition_state,memory_order_acquire)!=
       BANK_LOADING)
        return;
    int result=metadata_load_step(time_us_32());
    if(result>0) {
        char name[32];
        format_sample_filename(name,bank_job.bank,bank_job.sample,
                               audio_variant*2);
        if(audio_file_prepare_bank(name)!=FR_OK) {
            metadata_status.last_error=META_AUDIO;
            bank_state(BANK_ERROR);
        } else {
            bank_state(BANK_COMMITTING);
        }
    } else if(result<0) {
        bank_state(BANK_ERROR);
    }
}
#endif
