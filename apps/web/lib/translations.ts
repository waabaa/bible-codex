type TranslationMeta = {
  code: string
  label: string
  language: 'ko' | 'en' | 'az' | 'zh' | 'ja' | 'ru'
}

export const TRANSLATIONS: TranslationMeta[] = [
  { code: 'H1_GAE', label: '개역개정', language: 'ko' },
  { code: 'H0_RHV', label: '개역한글', language: 'ko' },
  { code: 'H2_SAE', label: '새번역', language: 'ko' },
  { code: 'H2_SAENEW', label: '새번역(개정)', language: 'ko' },
  { code: 'H3_COGNEW', label: '공동번역 개정', language: 'ko' },
  { code: 'H6_HKJV', label: '흠정역', language: 'ko' },
  { code: 'H7_HDB', label: '현대인의 성경', language: 'ko' },
  { code: 'H7_HDB_OLD', label: '현대인의 성경(구판)', language: 'ko' },
  { code: 'E0_NIV', label: 'NIV', language: 'en' },
  { code: 'E1_KJV', label: 'KJV', language: 'en' },
  { code: 'E2_NASB', label: 'NASB (1995)', language: 'en' },
  { code: 'E2_NASB_OLD', label: 'NASB (1977)', language: 'en' },
  { code: 'A0_AZER', label: '아제르바이잔어 성경', language: 'az' },
  { code: 'A0_AZER_back', label: '아제르바이잔어 성경(구판)', language: 'az' },
  { code: 'C0_GB', label: '중국어 和合本 (간체)', language: 'zh' },
  { code: 'C1_B5', label: '중국어 和合本 (번체)', language: 'zh' },
  { code: 'J0_KSNKI', label: '일본어 신개역', language: 'ja' },
  { code: 'J1_KKUG', label: '일본어 구어역', language: 'ja' },
  { code: 'J2_KSNKD', label: '일본어 신공동역', language: 'ja' },
  { code: 'R0_RUSSIA', label: '러시아어 Synodal', language: 'ru' },
]

export const FOOTNOTE_TRANSLATIONS: TranslationMeta[] = [
  { code: 'H4_FOOTNOTE', label: '공동번역 각주', language: 'ko' },
]

export const TRANSLATION_MAP: Record<string, string> = TRANSLATIONS.reduce(
  (acc, item) => ({ ...acc, [item.code]: item.label }),
  {} as Record<string, string>
)

export const FOOTNOTE_MAP: Record<string, string> = FOOTNOTE_TRANSLATIONS.reduce(
  (acc, item) => ({ ...acc, [item.code]: item.label }),
  {} as Record<string, string>
)

export const TRANSLATION_LANG_MAP: Record<string, string> = TRANSLATIONS.reduce(
  (acc, item) => ({ ...acc, [item.code]: item.language }),
  {} as Record<string, string>
)

export const TRANSLATION_CODES = TRANSLATIONS.map((t) => t.code)
export const FOOTNOTE_CODES = FOOTNOTE_TRANSLATIONS.map((t) => t.code)

export const BOOK_ORDER: Array<{ book: string; label: string; index: number }> = [
  ['Genesis', '창세기'],
  ['Exodus', '출애굽기'],
  ['Leviticus', '레위기'],
  ['Numbers', '민수기'],
  ['Deuteronomy', '신명기'],
  ['Joshua', '여호수아'],
  ['Judges', '사사기'],
  ['Ruth', '룻기'],
  ['1 Samuel', '사무엘상'],
  ['2 Samuel', '사무엘하'],
  ['1 Kings', '열왕기상'],
  ['2 Kings', '열왕기하'],
  ['1 Chronicles', '역대상'],
  ['2 Chronicles', '역대하'],
  ['Ezra', '에스라'],
  ['Nehemiah', '느헤미야'],
  ['Esther', '에스더'],
  ['Job', '욥기'],
  ['Psalms', '시편'],
  ['Proverbs', '잠언'],
  ['Ecclesiastes', '전도서'],
  ['Song of Songs', '아가'],
  ['Isaiah', '이사야'],
  ['Jeremiah', '예레미야'],
  ['Lamentations', '예레미야애가'],
  ['Ezekiel', '에스겔'],
  ['Daniel', '다니엘'],
  ['Hosea', '호세아'],
  ['Joel', '요엘'],
  ['Amos', '아모스'],
  ['Obadiah', '오바댜'],
  ['Jonah', '요나'],
  ['Micah', '미가'],
  ['Nahum', '나훔'],
  ['Habakkuk', '하박국'],
  ['Zephaniah', '스바냐'],
  ['Haggai', '학개'],
  ['Zechariah', '스가랴'],
  ['Malachi', '말라기'],
  ['Matthew', '마태복음'],
  ['Mark', '마가복음'],
  ['Luke', '누가복음'],
  ['John', '요한복음'],
  ['Acts', '사도행전'],
  ['Romans', '로마서'],
  ['1 Corinthians', '고린도전서'],
  ['2 Corinthians', '고린도후서'],
  ['Galatians', '갈라디아서'],
  ['Ephesians', '에베소서'],
  ['Philippians', '빌립보서'],
  ['Colossians', '골로새서'],
  ['1 Thessalonians', '데살로니가전서'],
  ['2 Thessalonians', '데살로니가후서'],
  ['1 Timothy', '디모데전서'],
  ['2 Timothy', '디모데후서'],
  ['Titus', '디도서'],
  ['Philemon', '빌레몬서'],
  ['Hebrews', '히브리서'],
  ['James', '야고보서'],
  ['1 Peter', '베드로전서'],
  ['2 Peter', '베드로후서'],
  ['1 John', '요한1서'],
  ['2 John', '요한2서'],
  ['3 John', '요한3서'],
  ['Jude', '유다서'],
  ['Revelation', '요한계시록'],
].map(([book, label], index) => ({ book, label, index }))

export const BOOK_LABELS = BOOK_ORDER.reduce(
  (acc, item) => ({ ...acc, [item.book]: item.label }),
  {} as Record<string, string>
)
