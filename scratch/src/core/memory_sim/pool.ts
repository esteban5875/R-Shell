import { AST_NODE, Ptr } from "../parser/AST/block.ts";

export class Arena {
  private pool: (AST_NODE | null)[] = [null]; // Index 0 = NULL

  public alloc<T extends AST_NODE>(node: T): Ptr {
    const ptr = this.pool.length;
    node.addr = ptr;
    this.pool.push(node);
    return ptr;
  }
  
  // Claims an address without storing a node yet, so children can be built with it as Parent
  public reserve(): Ptr {
    this.pool.push(null);
    return this.pool.length - 1;
  }

  // Commits a finished node into a reserved address
  public set<T extends AST_NODE>(ptr: Ptr, node: T): Ptr {
    node.addr = ptr;
    this.pool[ptr] = node;
    return ptr;
  }

  public get<T extends AST_NODE>(ptr: Ptr): T | null {
    return (this.pool[ptr] as T) ?? null;
  }
}