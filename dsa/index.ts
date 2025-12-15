class Node<T extends { toString(): string }> {
  constructor(
    public data: T,
    public next: Node<T> | null = null,
  ) {}

  public toString(): string {
    return this.data.toString();
  }
}

class List<T extends { toString(): string }> {
  private current: Node<T> | null;
  private head: Node<T> | null;

  constructor(
    headData: T | null = null,
    private size = 0,
  ) {
    if (headData) {
      this.head = this.current = new Node(headData);
    } else {
      this.head = this.current = null;
    }
  }

  public push(data: T): number {
    const node = new Node(data);

    if (!this.head) {
      this.head = node;
    } else {
      this.current!.next = node;
    }

    this.current = node;
    this.size += 1;

    return this.size;
  }

  public pop(): T | null {
    if (!this.head || !this.current) return null;
    let data: T | null = null;

    if (Object.is(this.head, this.current)) {
      data = this.head.data;
      this.head = this.current = null;
    } else {
      let iter: Node<T> = this.head;
      while (!Object.is(this.current, iter?.next)) {
        iter = iter.next!;
      }

      data = this.current.data;
      iter.next = null;
      this.current = iter;
    }

    this.size -= 1;
    return data;
  }

  public peek(): T | null {
    return this.current?.data ?? null;
  }

  public toString(): string {
    let iter = this.head;
    const nodes: Array<string> = [];
    while (iter) {
      nodes.push(iter.data.toString());
      iter = iter.next;
    }
    return nodes.join(", ");
  }
}

const list = new List<number>(1);
list.push(2);
list.push(3);
console.log(list.toString());
console.log(list.pop());
list.push(4);
console.log(list.toString());
console.log(list.pop());
list.push(5);
console.log(list.toString());
console.log(list.pop());
list.push(6);

console.log(list.toString());
console.log(list.peek());

const strings = new List("one");
strings.push("two");
strings.push("three");
strings.push("four");

console.log(strings.toString());
