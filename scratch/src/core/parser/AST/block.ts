export type Ptr = number;

export abstract class AST_NODE {
  public addr: Ptr = 0;
}

export type Actions = {
    Nodes: Ptr[]
}