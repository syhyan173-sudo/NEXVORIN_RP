import bcrypt from 'bcryptjs';

export async function hashPassword(password, cost) {
  return bcrypt.hash(password, cost);
}
