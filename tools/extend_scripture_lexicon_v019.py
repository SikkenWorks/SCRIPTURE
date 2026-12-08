#!/usr/bin/env python3
"""Append a curated lyric/voice vocabulary from CMUdict; preserve every existing pronunciation.
Run only when regenerating source, not for normal firmware builds. CMUdict license in native LICENSES.
"""
from pathlib import Path
import re, cmudict
p=Path(__file__).resolve().parents[1]/'vendor/etch-v1.88-source/firmware/fm1-native/scripture_lexicon.h'
t=p.read_text(); data=list(map(int,re.search(r'scripture_lex_phones\[\]=\{([^}]+)\}',t)[1].split(',')))
entries={w:(int(o),int(n)) for w,o,n in re.findall(r'\{"([A-Z\']+)",(\d+),(\d+)\}',t)}
assert len(entries)==len(re.findall(r'\{"',t))
phones='AH EH IY OW UW AE AA AO AW AY ER EY IH OY UH B CH D DH F G HH JH K L M N NG P R S SH T TH V W Y Z ZH'.split()
words='''ABANDON ABANDONED ABYSS ACOUSTIC ACOUSTICS AGONY ALIEN APPARITION ASLEEP AWAKEN AWAKENING BENEATH BLACKENED BLEED BLEEDING BLINDED BLOOM BURIED BURNED BURNING CAPTURED CHAOS CHASM CHILL CLARITY COLLAPSE CONFESSION COSMIC COSMOS CRAWLING CREATURE CRIMSON CURSED DECAY DECEPTION DELIVERANCE DEMONS DESPAIR DESTRUCTION DIGITAL DIMENSION DISTORTION DIVINE DREAMING DREAMER DRIFTING DROWNING EERIE ELECTRIC EMBRACE ENCHANTED ETERNAL ETERNITY EVOLVE EXHALE EXPRESSION FADING FALLEN FATHOM FEVER FLOATING FLOWING FORGIVENESS FRACTURE FRACTURED FRAGILE FREQUENCY FURIOUS GALAXY GHOSTS GLOWING GRIEF GROWLING HARMONY HAUNTING HEAVENLY HOLLOW HORIZON HOWLING HYPNOTIC ILLUSION IMMORTAL INFINITY INHALE INSANITY INVISIBLE ISOLATED JUDGMENT LAMENT LEGACY LINGER LONGING LUCID LULLABY MADNESS MELODY MERCY MODULATION MOONLIGHT MORTAL MURMUR NIGHTMARES OBLIVION OMINOUS ORBIT OVERTONE PARADOX PHANTOM PHONEME PHONEMES PITCHED POSSESSED PRAYERS PRESENCE PULSATING REBIRTH REDEMPTION REFLECTION RESONANCE RESONANT RESURRECTION REVERBERATION RHYTHMIC RITUALS ROBOTIC SACRED SALVATION SANCTUARY SCREAMING SCRIPTURES SERENITY SHATTERED SHIVER SHIVERING SINGER SINKING SLEEPLESS SORROW SPIRITUAL STILLNESS SUSTAIN SUSTAINED SYNTHESIZER SYNTHETIC TEMPEST TEXTURES TORMENT TRANSCEND TREMBLING TWILIGHT UNHOLY UNHEARD UNSEEN VENGEANCE VIBRATION VIBRATO VOCALS VORTEX WHISPERED WHISPERING WITHERING WOUNDED YEARNING'''.split()
d=cmudict.dict(); added=[]
for w in sorted(set(words)-entries.keys()):
    pron=d[w.lower()][0]; vals=[]
    for ph in pron:
        m=re.fullmatch(r'([A-Z]+)([012]?)',ph); name,stress=m.groups()
        vals.append(phones.index(name)+{'':0,'0':0,'1':64,'2':128}[stress])
    entries[w]=(len(data),len(vals));data.extend(vals);added.append(w)
assert len(data)<65536
start=t.index('static const uint8_t scripture_lex_phones[]'); end=t.index('\ntypedef struct',start)
t=t[:start]+'static const uint8_t scripture_lex_phones[]={'+','.join(map(str,data))+'};'+t[end:]
start=t.index('static const ScriptureLexEntry scripture_lex[]=');end=t.index('\n};',start)
t=t[:start]+'static const ScriptureLexEntry scripture_lex[]={\n'+''.join('{"%s",%d,%d},\n'%(w,*entries[w]) for w in sorted(entries)).rstrip('\n')+t[end:]
p.write_text(t);print(f'Added {len(added)} words; total {len(entries)}; new phoneme bytes {sum(entries[w][1] for w in added)}');print(' '.join(added))
