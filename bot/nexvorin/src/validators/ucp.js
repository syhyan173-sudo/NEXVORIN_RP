export const UCP_MIN_LENGTH = 3;
export const UCP_MAX_LENGTH = 20;
export const PASSWORD_MIN_LENGTH = 7;
export const PASSWORD_MAX_LENGTH = 32;

const UCP_PATTERN = /^[A-Za-z][A-Za-z0-9]+$/;
const PASSWORD_PATTERN = /^[A-Za-z0-9\[\]()_.@#]+$/;

export function validateUcpName(raw) {
  if (typeof raw !== 'string' || raw.length === 0) {
    return { ok: false, error: 'Nama UCP wajib diisi.' };
  }
  if (/\s/.test(raw)) {
    return { ok: false, error: 'Nama UCP tidak boleh mengandung spasi.' };
  }
  if (raw.includes('_')) {
    return { ok: false, error: 'Nama UCP tidak boleh mengandung underscore (_).' };
  }
  if (raw.length < UCP_MIN_LENGTH || raw.length > UCP_MAX_LENGTH) {
    return { ok: false, error: `Nama UCP harus ${UCP_MIN_LENGTH}–${UCP_MAX_LENGTH} karakter.` };
  }
  if (!UCP_PATTERN.test(raw)) {
    return { ok: false, error: 'Nama UCP hanya boleh berisi huruf dan angka serta diawali huruf.' };
  }
  return { ok: true, value: raw };
}

export function validatePassword(raw, confirmation) {
  if (typeof raw !== 'string' || raw.length === 0) {
    return { ok: false, error: 'Kata sandi wajib diisi.' };
  }
  if (raw.length < PASSWORD_MIN_LENGTH || raw.length > PASSWORD_MAX_LENGTH) {
    return { ok: false, error: `Kata sandi harus ${PASSWORD_MIN_LENGTH}–${PASSWORD_MAX_LENGTH} karakter.` };
  }
  if (!PASSWORD_PATTERN.test(raw)) {
    return { ok: false, error: 'Kata sandi hanya boleh berisi A-Z, a-z, 0-9, _ [ ] ( ) . @ dan #.' };
  }
  if (confirmation !== raw) {
    return { ok: false, error: 'Konfirmasi kata sandi tidak cocok.' };
  }
  return { ok: true, value: raw };
}
