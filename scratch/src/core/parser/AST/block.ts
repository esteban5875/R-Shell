export type Ptr = number;

export abstract class AST_NODE {
  public addr: Ptr = 0;
}

// Root of a parsed input: every top-level statement in order
export class Program extends AST_NODE {
  constructor(public readonly statements: Ptr[]) { super(); }
}

export type Actions = {
    Nodes: Ptr[]
}