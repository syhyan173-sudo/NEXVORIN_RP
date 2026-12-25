import { randomInt } from 'node:crypto';

export const VERIFY_CODE_LENGTH = 6;

export function generateVerificationCode(length = VERIFY_CODE_LENGTH) {
  if (!Number.isInteger(length) || length < 6 || length > 9) {
    throw new Error('Panjang kode verifikasi harus 6 sampai 9 digit.');
  }
  const minimum = 10 ** (length - 1);
  const maximum = 10 ** length;
  return randomInt(minimum, maximum);
}
