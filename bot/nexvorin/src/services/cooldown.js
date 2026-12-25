export class Cooldown {
  constructor(now = () => Date.now()) {
    this.now = now;
    this.entries = new Map();
  }

  remainingSeconds(key) {
    const until = this.entries.get(key);
    if (until === undefined) return 0;
    const remaining = until - this.now();
    if (remaining <= 0) {
      this.entries.delete(key);
      return 0;
    }
    return Math.ceil(remaining / 1000);
  }

  start(key, seconds) {
    if (seconds > 0) this.entries.set(key, this.now() + seconds * 1000);
  }

  clear() {
    this.entries.clear();
  }
}
